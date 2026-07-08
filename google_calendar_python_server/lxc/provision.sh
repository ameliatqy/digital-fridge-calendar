#!/bin/bash
# Runs inside the LXC container. Sets up Python and installs dependencies.
set -e

apt-get update -q
apt-get install -y --no-install-recommends python3 python3-pip python3-venv

cd /opt/gcal-server
python3 -m venv venv
venv/bin/pip install --quiet --upgrade pip
venv/bin/pip install --quiet -r requirements.txt

# Lock down the credentials file
chmod 600 /opt/gcal-server/service_account.json

echo "Provisioning complete."
echo "To start the server:"
echo "  pct enter <CTID>"
echo "  cd /opt/gcal-server && venv/bin/python app.py"
