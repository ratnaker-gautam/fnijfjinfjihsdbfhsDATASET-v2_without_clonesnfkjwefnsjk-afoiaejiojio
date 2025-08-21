//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
typedef enum {
  CLEAR,
  RAIN,
  SNOW,
  SANDSTORM,
  FOG
} weather_type;

// Define the weather probabilities
const float weather_probabilities[] = {
  0.3, // CLEAR
  0.2, // RAIN
  0.1, // SNOW
  0.2, // SANDSTORM
  0.2  // FOG
};

// Define the weather descriptions
const char *weather_descriptions[] = {
  "Clear skies",
  "Raining",
  "Snowing",
  "Sandstorm",
  "Foggy"
};

// Generate a random weather type
weather_type generate_weather() {
  float r = (float)rand() / RAND_MAX;

  for (int i = 0; i < sizeof(weather_probabilities) / sizeof(float); i++) {
    if (r < weather_probabilities[i]) {
      return i;
    }

    r -= weather_probabilities[i];
  }

  return CLEAR;
}

// Print the weather forecast
void print_weather_forecast(weather_type weather) {
  printf("The weather forecast is: %s\n", weather_descriptions[weather]);
}

int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Generate a random weather type
  weather_type weather = generate_weather();

  // Print the weather forecast
  print_weather_forecast(weather);

  return 0;
}