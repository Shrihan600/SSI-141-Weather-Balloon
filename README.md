# SSI-141 Weather Balloon

A fully freshman-driven Stanford Student Space Initiative project to collect atmospheric data from a high-altitude weather balloon. I wrote the C++ firmware for an Adafruit Feather nRF52840 driving the MPU, BMP and HTU sensors in the payload.

The launch flew on 7 February 2026. The payload travelled 30 miles from Stockton to Oakdale, California, and on recovery returned 100% of the flight data with the payload intact.

Full write-up: **https://shrihanmalkaram.netlify.app/projects/ssi-141-weather-balloon**

## What is in this repository

- `SSI-141-Weather-Balloon arduino code.ino` — the flight firmware: sensor setup, the sampling loop and logging
