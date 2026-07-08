#include "EPD_7in5h.h"
#include "GUI_Paint.h"
#include "fonts.h"
#include "ArduinoJson.h"
#include "time.h"

void draw_grid(int top_left_x, int top_left_y, int width, int height, int num_rows, int num_cols, int header_size) {
  // draw border
  Paint_DrawRectangle(top_left_x, top_left_y, top_left_x + width, top_left_y + height, EPD_7IN5H_BLACK, DOT_PIXEL_1X1, DRAW_FILL_EMPTY);

  // draw horizontal grid lines
  int row_size = ((height % num_rows == 0)? (height / num_rows ): (height / num_rows + 1));
  for(int i = 0; i < num_rows; i++){
    if(header_size == 0){
      Paint_DrawLine(top_left_x, row_size*i, top_left_x + width, row_size*i, EPD_7IN5H_BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
    }else{
      Paint_DrawRectangle(top_left_x, row_size*i, top_left_x + width, (row_size*i) + header_size, EPD_7IN5H_BLACK, DOT_PIXEL_1X1, DRAW_FILL_FULL);
    }
  }

  // draw vertical lines
  int col_size = ((width % num_cols == 0)? (width / num_cols ): (width / num_cols + 1));
  for(int i = 1; i < num_cols; i++){
    Paint_DrawLine(col_size*i, top_left_y, col_size*i, top_left_y+height, EPD_7IN5H_BLACK, DOT_PIXEL_1X1, LINE_STYLE_SOLID);
  }

}

void draw_grid_headings(struct tm timeinfo, int top_left_x, int top_left_y, int width, int height, int num_rows, int num_cols){
  const char* days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
  int day_number = timeinfo.tm_wday;

  int row_size = ((height % num_rows == 0)? (height / num_rows ): (height / num_rows + 1));
  int col_size = ((width % num_cols == 0)? (width / num_cols ): (width / num_cols + 1));

  for(int i = 0; i < num_rows; i++){
    int grid_top_left_y = top_left_y+(row_size*i);
    

    for(int j = 0; j < num_cols; j++){
        int grid_top_left_x = top_left_x+(col_size*j);
        Paint_DrawString_EN(grid_top_left_x, grid_top_left_y, days[day_number], &Font16, EPD_7IN5H_BLACK, EPD_7IN5H_WHITE);
        day_number = (day_number+1 == 7) ? 0 : day_number+1;
      }
  }
}

void draw_events(JsonArray events, struct tm timeinfo, int top_left_x, int top_left_y, int width, int height, int num_rows, int num_cols, int header_size, std::unordered_map<std::string, int> color_map){
  int row_size = ((height % num_rows == 0)? (height / num_rows ): (height / num_rows + 1));
  int col_size = ((width % num_cols == 0)? (width / num_cols ): (width / num_cols + 1));
  struct tm next_timeinfo = timeinfo;

  for(int i = 0; i < num_rows; i++){
    
    for(int j = 0; j < num_cols; j++){
        int grid_top_left_x = top_left_x+(col_size*j);
        int current_height = top_left_y+(row_size*i) + header_size + 2;

        for (JsonObject event : events) {
          struct tm event_start_tm = {0};
          const char* event_start_str = event["start"];
          char* start_date_status = strptime(event_start_str, "%Y-%m-%dT%H:%M:%S%z", &event_start_tm);

          if((next_timeinfo.tm_year == event_start_tm.tm_year)&&(next_timeinfo.tm_mon == event_start_tm.tm_mon)&&(next_timeinfo.tm_mday == event_start_tm.tm_mday)){
            const char* summary_raw = event["summary"];

            char formatted_time[8];
            if(strlen(event_start_str) == 10){
              strcpy(formatted_time, "All-day");
            }else{
              strftime(formatted_time, sizeof(formatted_time), "%H:%M", &event_start_tm);
            }
            
            char buffer[36];
            const char* summary = (sizeof(summary) >= sizeof(buffer)) ? strndup(summary_raw, 35)  : summary_raw;
            snprintf(buffer, sizeof(buffer), "%s  %s", formatted_time, summary);
            printf("%s %d %d\n", buffer, event_start_tm.tm_hour, event_start_tm.tm_min);
            Paint_DrawString_EN(grid_top_left_x, current_height, buffer, &Font12, EPD_7IN5H_WHITE, color_map[event["calendar_name"]]);
            current_height += 15;
          }
        }
        next_timeinfo.tm_mday += 1;
        mktime(&next_timeinfo);
      }
  }


}