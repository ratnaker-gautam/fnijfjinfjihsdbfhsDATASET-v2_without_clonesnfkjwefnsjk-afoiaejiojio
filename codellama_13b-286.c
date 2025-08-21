//Code Llama-13B DATASET v1.0 Category: Weather simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  int temperature = 20;
  int humidity = 50;
  int wind_speed = 10;
  int precipitation = 0;

  for (int i = 0; i < 10; i++) {
    temperature += rand() % 3 - 1;
    humidity += rand() % 5 - 2;
    wind_speed += rand() % 5 - 2;
    precipitation += rand() % 10 - 5;

    printf("Weather Conditions: ");
    printf("Temperature: %d°C, ", temperature);
    printf("Humidity: %d%%, ", humidity);
    printf("Wind Speed: %d m/s, ", wind_speed);
    printf("Precipitation: %d mm\n", precipitation);

    if (temperature < 0) {
      printf("Freezing weather conditions detected.\n");
    } else if (temperature > 25) {
      printf("Extreme heat conditions detected.\n");
    }

    if (humidity < 20) {
      printf("Dry weather conditions detected.\n");
    } else if (humidity > 80) {
      printf("Extreme humidity conditions detected.\n");
    }

    if (wind_speed > 30) {
      printf("Strong winds detected.\n");
    } else if (wind_speed < 10) {
      printf("Calm weather conditions detected.\n");
    }

    if (precipitation > 20) {
      printf("Heavy precipitation detected.\n");
    } else if (precipitation < 10) {
      printf("Little precipitation detected.\n");
    }

    printf("\n");
    sleep(1);
  }

  return 0;
}