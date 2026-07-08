import datetime
from flask import Flask, jsonify
from google.oauth2 import service_account
from googleapiclient.discovery import build
from zoneinfo import ZoneInfo
import logging

# Path to your service account JSON file
SERVICE_ACCOUNT_FILE = "service_account.json"
SCOPES = ["https://www.googleapis.com/auth/calendar.readonly"]
calendars = {
    # PERSON_NAME: ["PERSONS_CALENDAR_ID@group.calendar.google.com"]
}
TIME_ZONE = "America/Los_Angeles"

app = Flask(__name__)
app.logger.setLevel(logging.INFO)

def get_calendar_service():
    creds = service_account.Credentials.from_service_account_file(
        SERVICE_ACCOUNT_FILE, scopes=SCOPES
    )
    return build("calendar", "v3", credentials=creds)

def fetch_events(calendar_id, start_time, end_time):
    service = get_calendar_service()
    
    events_result = service.events().list(
        calendarId=calendar_id,
        timeMin=start_time,
        timeMax=end_time,
        singleEvents=True,
        orderBy="startTime",
    ).execute()

    events = []
    for event in events_result.get("items", []):
        events.append({
            "summary": event.get("summary", "No title"),
            "start": event["start"].get("dateTime", event["start"].get("date")),
            "end": event["end"].get("dateTime", event["end"].get("date")),
        })
    return events

@app.route("/events/days/<int:days_ahead>")
def get_events_days(days_ahead):
    try:
        start_time = datetime.datetime.combine(datetime.datetime.now(ZoneInfo(TIME_ZONE)).date(), datetime.time(0,0)).isoformat() + "Z"
        end_time = (datetime.datetime.combine(datetime.datetime.now(ZoneInfo(TIME_ZONE)).date(), datetime.time(0,0)) + datetime.timedelta(days=days_ahead)).isoformat() + "Z"
        app.logger.info(f"Queried events from {start_time} to {end_time}")

        events = {}
        for calendar_name, calendar_ids in calendars.items():
            events[calendar_name] = []
            for calendar_id in calendar_ids:
                events[calendar_name].extend(fetch_events(calendar_id, start_time, end_time))
        
        items = []
        for calendar_name, calendar_events in events.items():
            for event in calendar_events:
                event["calendar_name"] = calendar_name 
                items.append(event)
        items = sorted(items, key=lambda k:k["start"])

        return jsonify({"items": items})
    except Exception as e:
        return jsonify({"error": str(e)}), 500

@app.route("/health")
def health():
    return jsonify({"status": "ok"})

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=8080, debug=False)
