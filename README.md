# Digital Fridge Calendar

This repository contains all the code and artifacts I created and/or used to build a digital calendar for my fridge. You can read all about it on my blog [here](https://www.wholistic-ai.com/projects/digital-fridge-calendar).

## Repository Structure
This repository contains three major sections:
* ESP32: This folder contains the C code uploaded to the [ESP32-S3-N16R8 microcontroller](https://www.amazon.com/dp/B0F5QCK6X5?ref=ppx_yo2ov_dt_b_fed_asin_title) using the [Arduino IDE](https://docs.arduino.cc/software/ide/). It fetches the Google Calendar data from the Python server and displays it on the [Waveshare 7.5inch e-Paper display (H)](https://www.waveshare.com/7.5inch-e-paper-hat-h.htm?srsltid=AfmBOorRw1lWpxWPCaLbDDtIEOxzafS1Ryo5MMDLW8lfFJ5-w3yycv-w). Its base is the Waveshare e-Paper demo code (provided [here](https://www.waveshare.com/wiki/7.5inch_e-Paper_HAT_(H)_Manual?srsltid=AfmBOoogbrEbHHbUd_ZRUjk2JHwX80Dtg4mdy6gRsA3ar8Sgpo3F1fcI#ESP32)) - I just added and/or heavily modified the following files:
    * Wifi_Utils: Functions to manage Wifi Connection needed to connect to the Google Calendar Python Server
    * Draw_Utils: Functions used to draw the calendar on the e-Papaer Screen
    * ESP32.ino: Entrypoint file that fetches Google Calendar data and displays it on startup and at the start of each day (i.e. 12 midnight local timezone).
* frame_models: This folder contains both the Blender and STL files used to print the fridge container frame for the [Waveshare 7.5inch e-Paper display (H)](https://www.waveshare.com/7.5inch-e-paper-hat-h.htm?srsltid=AfmBOorRw1lWpxWPCaLbDDtIEOxzafS1Ryo5MMDLW8lfFJ5-w3yycv-w)
* google_calendar_python_server: The folder contains the Python server code used to fetch Google Calendar data and events and returns it to the ESP32 microcontroller for display.
* schematic: Contains KiCad schematics for the project

## Quick start
1. Create credentials
    * In ESP32 folder, create file `arduino_secrets`
    * In google folder, copy over Google Service Account credentials JSON file. You should get these credentials from your Google Cloud account.
2. Fill in names and Google Calendar details in the following areas:
    * In `ESP/ESP32.ino`, fill in the perople's name with the colors you want to assign them to in the `COLOR_MAP` variable
    * In `google_calendar_python_server/app.py`, fill in the `calendars` dictionary with people's name and their respective calendars
