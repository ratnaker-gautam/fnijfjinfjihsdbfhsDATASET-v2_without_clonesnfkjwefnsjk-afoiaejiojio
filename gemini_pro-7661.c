//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Weather simulation variables
int temperature = 70;
int humidity = 50;
int wind_speed = 10;
int precipitation = 0;

// Main weather simulation loop
int main() {
  while (1) {
    // Update weather variables
    temperature += rand() % 5 - 2;
    humidity += rand() % 5 - 2;
    wind_speed += rand() % 5 - 2;
    precipitation += rand() % 5 - 2;

    // Display weather conditions
    printf("Current weather conditions:\n");
    printf(" - Temperature: %d degrees Fahrenheit\n", temperature);
    printf(" - Humidity: %d%% relative humidity\n", humidity);
    printf(" - Wind speed: %d mph\n", wind_speed);
    if (precipitation > 0) {
      printf(" - Precipitation: %d%% chance of rain\n", precipitation);
    } else {
      printf(" - Precipitation: No rain expected\n");
    }

    // Check for extreme weather conditions
    if (temperature > 100) {
      printf("Extreme heat warning! Please stay indoors and drink plenty of water.\n");
    } else if (temperature < 32) {
      printf("Extreme cold warning! Please dress warmly and cover exposed skin.\n");
    }
    if (humidity > 90) {
      printf("High humidity warning! Please take precautions to avoid heat exhaustion.\n");
    }
    if (wind_speed > 50) {
      printf("High wind warning! Please secure loose objects and avoid outdoor activities.\n");
    }
    if (precipitation > 75) {
      printf("Heavy rain warning! Please stay indoors and avoid driving.\n");
    }

    // Sleep for 1 second
    sleep(1);
  }

  return 0;
}