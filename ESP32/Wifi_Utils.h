#ifndef __WIFI_UTILS_H
#define __WIFI_UTILS_H

#include "ArduinoJson.h"

bool connect_to_wifi(void);
void disconnect_from_wifi(void);
void printWifiStatus(void);
JsonDocument send_calendar_api_request();

#endif