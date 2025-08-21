//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 30
#define NUM_HOURS 24
#define NUM_LOCATIONS 10

// Weather data structure
typedef struct weather {
  float temperature;  // in Celsius
  float humidity;     // in %
  float wind_speed;   // in m/s
  float precipitation; // in mm
} weather_t;

// Location data structure
typedef struct location {
  char *name;
  float latitude;  // in degrees
  float longitude; // in degrees
} location_t;

// Generate random weather data
weather_t generate_weather(void) {
  weather_t weather;
  weather.temperature = (rand() % 40) - 20;
  weather.humidity = (rand() % 100) / 100.0;
  weather.wind_speed = (rand() % 10) + 1;
  weather.precipitation = (rand() % 10) / 10.0;
  return weather;
}

// Generate random location data
location_t generate_location(void) {
  location_t location;
  location.name = malloc(20);
  sprintf(location.name, "Location %d", rand() % 10);
  location.latitude = (rand() % 180) - 90;
  location.longitude = (rand() % 360) - 180;
  return location;
}

// Print weather data
void print_weather(weather_t weather) {
  printf("Temperature: %.1f C\n", weather.temperature);
  printf("Humidity: %.2f %%\n", weather.humidity);
  printf("Wind speed: %.1f m/s\n", weather.wind_speed);
  printf("Precipitation: %.1f mm\n", weather.precipitation);
}

// Print location data
void print_location(location_t location) {
  printf("Name: %s\n", location.name);
  printf("Latitude: %.2f degrees\n", location.latitude);
  printf("Longitude: %.2f degrees\n", location.longitude);
}

// Main function
int main(void) {
  // Seed random number generator
  srand(time(NULL));

  // Generate weather and location data
  weather_t weather[NUM_DAYS][NUM_HOURS][NUM_LOCATIONS];
  location_t locations[NUM_LOCATIONS];
  for (int i = 0; i < NUM_DAYS; i++) {
    for (int j = 0; j < NUM_HOURS; j++) {
      for (int k = 0; k < NUM_LOCATIONS; k++) {
        weather[i][j][k] = generate_weather();
        locations[k] = generate_location();
      }
    }
  }

  // Print weather and location data
  for (int i = 0; i < NUM_DAYS; i++) {
    printf("Day %d:\n", i + 1);
    for (int j = 0; j < NUM_HOURS; j++) {
      printf("Hour %d:\n", j + 1);
      for (int k = 0; k < NUM_LOCATIONS; k++) {
        printf("Location %s:\n", locations[k].name);
        print_weather(weather[i][j][k]);
        printf("\n");
      }
    }
    printf("\n");
  }

  // Free location data
  for (int i = 0; i < NUM_LOCATIONS; i++) {
    free(locations[i].name);
  }

  return 0;
}