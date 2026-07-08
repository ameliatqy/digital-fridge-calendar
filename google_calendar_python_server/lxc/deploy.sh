#!/bin/bash
# Run this from the Proxmox host shell.
# Creates an LXC container and deploys the Google Calendar server.
set -e

# ── Config — adjust these ──────────────────────────────────────────────────────
CTID=112                         # Container ID (pick a free one)
HOSTNAME=gcal-server
STORAGE=local-lvm                # Storage pool for the container disk
TEMPLATE="local:vztmpl/ubuntu-22.04-standard_22.04-1_amd64.tar.zst"
MEMORY=256                       # MB
DISK=2                           # GB
CORES=1
BRIDGE=vmbr0
# Leave blank to use DHCP, or set a static IP like "192.168.1.50/24"
IP=""
GATEWAY=""

APP_SRC="$(cd "$(dirname "$0")/.." && pwd)"  # parent dir of lxc/
# ──────────────────────────────────────────────────────────────────────────────

# Download Ubuntu template if not already present
pveam update
pveam download local ubuntu-22.04-standard_22.04-1_amd64.tar.zst 2>/dev/null || true

# Build network config string
if [ -n "$IP" ] && [ -n "$GATEWAY" ]; then
    NET="ip=$IP,gw=$GATEWAY"
else
    NET="ip=dhcp"
fi

# Create the container
pct create "$CTID" "$TEMPLATE" \
    --hostname "$HOSTNAME" \
    --memory "$MEMORY" \
    --cores "$CORES" \
    --rootfs "$STORAGE:$DISK" \
    --net0 "name=eth0,bridge=$BRIDGE,$NET" \
    --unprivileged 1 \
    --features nesting=0

pct start "$CTID"
sleep 3  # let it boot

# Copy app files into the container
pct exec "$CTID" -- mkdir -p /opt/gcal-server
pct push "$CTID" "$APP_SRC/app.py"              /opt/gcal-server/app.py
pct push "$CTID" "$APP_SRC/requirements.txt"    /opt/gcal-server/requirements.txt
pct push "$CTID" "$APP_SRC/service_account.json" /opt/gcal-server/service_account.json
pct push "$CTID" "$APP_SRC/lxc/provision.sh"   /tmp/provision.sh

# Run provisioner inside the container
pct exec "$CTID" -- bash /tmp/provision.sh

echo ""
echo "Done! Container $CTID is running."
echo "Connect: pct enter $CTID"
echo "App:     cd /opt/gcal-server && python3 app.py"
