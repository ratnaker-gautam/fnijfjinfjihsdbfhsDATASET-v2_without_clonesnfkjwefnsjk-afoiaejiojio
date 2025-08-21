//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather types
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  STORMY
} weather_type;

// Define the weather probabilities
const float sunny_prob = 0.3;
const float cloudy_prob = 0.4;
const float rainy_prob = 0.2;
const float stormy_prob = 0.1;

// Generate a random weather type
weather_type get_weather_type() {
  float r = (float) rand() / RAND_MAX;
  if (r < sunny_prob) {
    return SUNNY;
  } else if (r < cloudy_prob) {
    return CLOUDY;
  } else if (r < rainy_prob) {
    return RAINY;
  } else {
    return STORMY;
  }
}

// Print the weather type
void print_weather_type(weather_type weather) {
  switch (weather) {
    case SUNNY:
      printf("The weather is sunny.\n");
      break;
    case CLOUDY:
      printf("The weather is cloudy.\n");
      break;
    case RAINY:
      printf("The weather is rainy.\n");
      break;
    case STORMY:
      printf("The weather is stormy.\n");
      break;
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Get the weather type
  weather_type weather = get_weather_type();

  // Print the weather type
  print_weather_type(weather);

  return 0;
}