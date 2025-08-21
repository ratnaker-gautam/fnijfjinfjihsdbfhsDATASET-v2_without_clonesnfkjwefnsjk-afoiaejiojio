//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {SUNNY, CLOUDY, RAINY, STORMY} Weather;

int main() {
  srand(time(NULL));
  Weather weather = SUNNY;
  int temperature = 20;

  while (1) {
    // Simulate weather change
    int randomNumber = rand() % 4;
    weather = randomNumber;

    // Simulate temperature change
    if (weather == SUNNY) {
      temperature += rand() % 3;
    } else if (weather == CLOUDY) {
      temperature -= rand() % 3;
    } else if (weather == RAINY) {
      temperature -= rand() % 5;
    } else if (weather == STORMY) {
      temperature -= rand() % 10;
    }

    // Display weather and temperature
    printf("Weather: ");
    switch (weather) {
      case SUNNY:
        printf("Sunny");
        break;
      case CLOUDY:
        printf("Cloudy");
        break;
      case RAINY:
        printf("Rainy");
        break;
      case STORMY:
        printf("Stormy");
        break;
    }
    printf(" Temperature: %d\n", temperature);

    // Delay for 1 second
    sleep(1);
  }

  return 0;
}