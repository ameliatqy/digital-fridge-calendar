/*
  Web client

  This sketch connects to a website (http://www.google.com)
  using the WiFi module.

  This example is written for a network using WPA encryption. For
  WEP or WPA, change the WiFi.begin() call accordingly.

  This example is written for a network using WPA encryption. For
  WEP or WPA, change the WiFi.begin() call accordingly.


  created 13 July 2010
  by dlf (Metodo2 srl)
  modified 31 May 2012
  by Tom Igoe

  Find the full UNO R4 WiFi Network documentation here:
  https://docs.arduino.cc/tutorials/uno-r4-wifi/wifi-examples#wi-fi-web-client
 */

#include "Wifi_Utils.h"
#include "WiFi.h"
#include "ArduinoHttpClient.h"
#include "arduino_secrets.h"
#include "time.h"

///////please enter your sensitive data in the Secret tab/arduino_secrets.h
char ssid[] = SECRET_SSID;        // your network SSID (name)
char pass[] = SECRET_PASS;    // your network password (use for WPA, or use as key for WEP)
int keyIndex = 0;            // your network key index number (needed only for WEP)

/* -------------------------------------------------------------------------- */
bool connect_to_wifi() {
/* -------------------------------------------------------------------------- */
  WiFi.mode(WIFI_STA);
  if (WiFi.status() == WL_CONNECTED) {
    printWifiStatus();
    return true;
  }

  WiFi.begin(ssid, pass);

  unsigned long startAttemptTime = millis();
  const unsigned long timeoutMs = 15000; // 15-second max timeout

  while (WiFi.status() != WL_CONNECTED && (millis() - startAttemptTime) < timeoutMs) {
    delay(250);
  }

  if (WiFi.status() == WL_CONNECTED) {
    printWifiStatus();
    return true;
  }

  Serial.println("WiFi connection timed out.");
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  return false;
}

/* -------------------------------------------------------------------------- */
void disconnect_from_wifi() {
/* -------------------------------------------------------------------------- */
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  delay(5000);
  printWifiStatus();
}

JsonDocument send_calendar_api_request() {
  WiFiClient wifi;
  HttpClient http = HttpClient(wifi, "192.168.50.4", 8080);
  String path = "/events/days/7";

  printf("Fetching events...\n");
  http.beginRequest();
  http.get(path);
  http.endRequest();

  int statusCode = http.responseStatusCode();
  String response = http.responseBody();

  if (statusCode == 200) {
    printf("Succeeded to get events\n");
      JsonDocument doc;
      deserializeJson(doc, response);
      return doc;
  } else {
    printf("Failed to get events, HTTP code: %d\n", statusCode);
  }
}


/* -------------------------------------------------------------------------- */
void printWifiStatus() {
/* -------------------------------------------------------------------------- */  
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your board's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");
}
