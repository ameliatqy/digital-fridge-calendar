#include "EPD_7in5h.h"
#include "GUI_Paint.h"
#include "fonts.h"
#include "ImageData.h"
#include "Draw_Utils.h"
#include "Wifi_Utils.h"
#include "ArduinoJson.h"

std::unordered_map<std::string, int> COLOR_MAP = {
    // {PERSON_NAME, PERSON_COLOR (i.e. EPD_7IN5H_BLACK)}
};

int TOP_LEFT_X = 1;
int TOP_LEFT_Y = 8;
int BORDER_SIZE = 1;
int NUM_ROWS = 2;
int NUM_COLS = 3;
int HEADER_SIZE = 25;

void setup() {
    DEV_Module_Init();

    printf("psramFound():        %s\n", psramFound() ? "YES" : "NO");
    printf("psramInit():         %s\n", psramInit() ? "OK" : "FAIL");
    printf("ESP.getPsramSize():  %u\n", ESP.getPsramSize());
    printf("ESP.getFreePsram():  %u\n", ESP.getFreePsram());
    printf("MALLOC_CAP_SPIRAM:   %u\n", heap_caps_get_total_size(MALLOC_CAP_SPIRAM));

    bool success = false;

    if(connect_to_wifi()){
        configTime(0, 0, "pool.ntp.org", "time.google.com", "time.cloudflare.com");
        setenv("TZ", "PST8PDT,M3.2.0,M11.1.0", 1); 
        tzset();
        struct tm timeinfo;
        if (getLocalTime(&timeinfo)) {
            JsonDocument doc = send_calendar_api_request();
            JsonArray items = doc["items"].as<JsonArray>();
            disconnect_from_wifi();
            
            printf("e-Paper Init and Clear...\r\n");
            EPD_7IN5H_Init();
            EPD_7IN5H_Clear(EPD_7IN5H_WHITE); // White
            DEV_Delay_ms(2000);

            //Create a new image cache
            UBYTE *Image;
            UWORD Imagesize = ((EPD_7IN5H_WIDTH % 4 == 0)? (EPD_7IN5H_WIDTH / 4 ): (EPD_7IN5H_WIDTH / 4 + 1)) * EPD_7IN5H_HEIGHT;
            if((Image = (UBYTE *)ps_malloc(Imagesize)) == NULL) {
                printf("Failed to apply for memory...\r\n");
                while(1);
            }
            printf("Paint_NewImage\r\n");
            Paint_NewImage(Image, EPD_7IN5H_WIDTH, EPD_7IN5H_HEIGHT, 0, EPD_7IN5H_WHITE);
            Paint_SetScale(4);

            //1.Select Image
            printf("SelectImage:BlackImage\r\n");
            Paint_SelectImage(Image);
            Paint_Clear(EPD_7IN5H_WHITE);

            // 2.Drawing on the image
            printf("Drawing:BlackImage\r\n");
            int width = EPD_7IN5H_WIDTH-TOP_LEFT_X-BORDER_SIZE;
            int height = EPD_7IN5H_HEIGHT-BORDER_SIZE-TOP_LEFT_Y;
            draw_grid(TOP_LEFT_X, TOP_LEFT_Y, width, height, NUM_ROWS, NUM_COLS, HEADER_SIZE);
            draw_grid_headings(timeinfo, TOP_LEFT_X, TOP_LEFT_Y, width, height, NUM_ROWS, NUM_COLS);
            draw_events(items, timeinfo, TOP_LEFT_X, TOP_LEFT_Y, width, height, NUM_ROWS, NUM_COLS, HEADER_SIZE, COLOR_MAP);

            printf("EPD_Display\r\n");
            EPD_7IN5H_Display(Image);

            EPD_7IN5H_Sleep();
            DEV_Delay_ms(3000);
            DEV_Module_Exit();
            
            Serial.printf("Calculate sleep time\n");
            long seconds_past_midnight =  (timeinfo.tm_hour * 3600) + (timeinfo.tm_min * 60) + timeinfo.tm_sec;
            long seconds_in_a_day = 86400;
            long seconds_until_midnight = seconds_in_a_day - seconds_past_midnight;
            if (seconds_until_midnight < 60) seconds_until_midnight = 86400; // Guard against waking 1 second before midnight
            
            Serial.printf("Enable wakeup timer\n");
            esp_sleep_enable_timer_wakeup(seconds_until_midnight * 1000000ULL);
            Serial.printf("Going to sleep now for %d seconds...\n", seconds_until_midnight);
            success = true;
        }
    }

    if (!success) {
        disconnect_from_wifi();
        DEV_Module_Exit();
        esp_sleep_enable_timer_wakeup(1800ULL * 1000000ULL);
    }

    
    Serial.flush(); // Wait for serial transmission to finish
    esp_deep_sleep_start();   
}

void loop() {
    
}