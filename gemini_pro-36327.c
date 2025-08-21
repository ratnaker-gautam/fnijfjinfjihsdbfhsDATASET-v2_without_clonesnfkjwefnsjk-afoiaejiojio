//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: futuristic
#include <stdio.h>
#include <math.h>

// Define the weather types
#define CLEAR 0
#define RAIN 1
#define SNOW 2
#define WINDY 3
#define STORM 4

// Define the weather probabilities
#define CLEAR_PROB 0.5
#define RAIN_PROB 0.2
#define SNOW_PROB 0.1
#define WINDY_PROB 0.1
#define STORM_PROB 0.05

// Define the weather durations
#define CLEAR_DURATION 1
#define RAIN_DURATION 2
#define SNOW_DURATION 3
#define WINDY_DURATION 1
#define STORM_DURATION 4

// Define the temperature ranges
#define COLD_TEMP 0
#define COOL_TEMP 10
#define WARM_TEMP 20
#define HOT_TEMP 30

// Define the humidity ranges
#define LOW_HUMIDITY 0
#define MEDIUM_HUMIDITY 50
#define HIGH_HUMIDITY 100

// Initialize the weather simulation
int main() {
  // Set the initial weather conditions
  int weather = CLEAR;
  int temperature = COLD_TEMP;
  int humidity = LOW_HUMIDITY;
  int duration = 0;

  // Start the weather simulation loop
  while (1) {
    // Update the weather conditions
    switch (weather) {
      case CLEAR:
        temperature += 1;
        humidity -= 1;
        break;
      case RAIN:
        temperature -= 1;
        humidity += 1;
        break;
      case SNOW:
        temperature -= 2;
        humidity += 1;
        break;
      case WINDY:
        temperature -= 1;
        humidity -= 1;
        break;
      case STORM:
        temperature -= 3;
        humidity += 2;
        break;
    }

    // Update the duration of the current weather condition
    duration++;

    // Check if the current weather condition has ended
    if (duration >= CLEAR_DURATION && weather == CLEAR) {
      weather = RAIN;
      duration = 0;
    } else if (duration >= RAIN_DURATION && weather == RAIN) {
      weather = SNOW;
      duration = 0;
    } else if (duration >= SNOW_DURATION && weather == SNOW) {
      weather = WINDY;
      duration = 0;
    } else if (duration >= WINDY_DURATION && weather == WINDY) {
      weather = STORM;
      duration = 0;
    } else if (duration >= STORM_DURATION && weather == STORM) {
      weather = CLEAR;
      duration = 0;
    }

    // Print the current weather conditions
    printf("Weather: ");
    switch (weather) {
      case CLEAR:
        printf("Clear");
        break;
      case RAIN:
        printf("Rain");
        break;
      case SNOW:
        printf("Snow");
        break;
      case WINDY:
        printf("Windy");
        break;
      case STORM:
        printf("Storm");
        break;
    }
    printf("\n");

    printf("Temperature: %d°C\n", temperature);
    printf("Humidity: %d%%\n", humidity);
    printf("\n");

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}