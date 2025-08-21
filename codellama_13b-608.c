//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: retro
/*
 * Weather Simulation Program
 * By: [Your Name]
 * Date: [Today's Date]
 *
 * This program simulates a weather system by generating random weather conditions
 * and displaying them on the screen. The weather conditions include temperature,
 * humidity, wind speed, and precipitation.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 100
#define MIN_TEMP 0
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 100
#define MIN_WIND_SPEED 0
#define MAX_PRECIPITATION 100
#define MIN_PRECIPITATION 0

int main() {
  srand(time(NULL));

  int temperature, humidity, wind_speed, precipitation;

  while (1) {
    temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    precipitation = rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1) + MIN_PRECIPITATION;

    printf("Temperature: %d\n", temperature);
    printf("Humidity: %d\n", humidity);
    printf("Wind Speed: %d\n", wind_speed);
    printf("Precipitation: %d\n", precipitation);

    if (precipitation > 0) {
      printf("Rain!\n");
    } else if (precipitation < 0) {
      printf("Snow!\n");
    } else {
      printf("Clear Skies!\n");
    }

    printf("====================================\n");
  }

  return 0;
}