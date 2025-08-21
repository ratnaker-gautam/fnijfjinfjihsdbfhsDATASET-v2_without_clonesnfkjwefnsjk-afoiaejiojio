//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather states
enum weather { SUNNY, CLOUDY, RAINY, STORMY };

// Define the names of the weather states
char *weather_names[] = { "Sunny", "Cloudy", "Rainy", "Stormy" };

// Define the probabilities of each weather state
double weather_probabilities[] = { 0.3, 0.4, 0.2, 0.1 };

// Define the number of days to simulate
int num_days = 1000;

// Simulate the weather for the given number of days
void simulate_weather(int num_days) {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array to store the weather for each day
  enum weather weather_array[num_days];

  // Simulate the weather for each day
  for (int i = 0; i < num_days; i++) {
    // Generate a random number between 0 and 1
    double random_number = (double)rand() / (double)RAND_MAX;

    // Determine the weather state for the day
    enum weather weather_state;
    for (int j = 0; j < 4; j++) {
      if (random_number < weather_probabilities[j]) {
        weather_state = j;
        break;
      }
    }

    // Store the weather state for the day
    weather_array[i] = weather_state;
  }

  // Print the weather for each day
  for (int i = 0; i < num_days; i++) {
    printf("Day %d: %s\n", i + 1, weather_names[weather_array[i]]);
  }
}

int main() {
  // Simulate the weather for the given number of days
  simulate_weather(num_days);

  return 0;
}