//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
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

// Define the weather transition probabilities
const double transition_probabilities[4][4] = {
  { 0.7, 0.2, 0.1, 0.0 },
  { 0.3, 0.5, 0.2, 0.0 },
  { 0.1, 0.2, 0.6, 0.1 },
  { 0.0, 0.1, 0.2, 0.7 }
};

// Generate a random weather type
weather_type generate_weather_type() {
  double r = (double)rand() / (double)RAND_MAX;
  double cumulative_probability = 0.0;

  for (int i = 0; i < 4; i++) {
    cumulative_probability += transition_probabilities[0][i];
    if (r < cumulative_probability) {
      return i;
    }
  }

  return -1;  // This should never happen
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
  // Initialize the weather to sunny
  weather_type weather = SUNNY;

  // Simulate the weather for each day
  for (int i = 0; i < num_days; i++) {
    // Generate a random weather type
    weather = generate_weather_type();

    // Print the weather type
    switch (weather) {
      case SUNNY:
        printf("Sunny\n");
        break;
      case CLOUDY:
        printf("Cloudy\n");
        break;
      case RAINY:
        printf("Rainy\n");
        break;
      case STORMY:
        printf("Stormy\n");
        break;
    }
  }
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Simulate the weather for 10 days
  simulate_weather(10);

  return 0;
}