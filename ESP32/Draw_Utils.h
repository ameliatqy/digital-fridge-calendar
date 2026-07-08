#ifndef __DRAW_UTILS_H
#define __DRAW_UTILS_H

#include "ArduinoJson.h"

void draw_grid(int top_left_x, int top_left_y, int width, int height, int num_rows, int num_cols, int header_size);
void draw_grid_headings(struct tm timeinfo, int top_left_x, int top_left_y, int width, int height, int num_rows, int num_cols);
void draw_events(JsonArray events, struct tm timeinfo, int top_left_x, int top_left_y, int width, int height, int num_rows, int num_cols, int header_size, std::unordered_map<std::string, int> color_map);


#endif