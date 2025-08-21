//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of days to simulate
#define NUM_DAYS 365

// Define the minimum and maximum temperature values
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the probability of rain
#define PROB_RAIN 0.3

// Define the probability of snow
#define PROB_SNOW 0.1

// Define the probability of a thunderstorm
#define PROB_THUNDERSTORM 0.05

// Generate a random number between 0 and 1
double rand01() {
  return (double)rand() / (double)RAND_MAX;
}

// Generate a random temperature value
double rand_temp() {
  return MIN_TEMP + (MAX_TEMP - MIN_TEMP) * rand01();
}

// Generate a random weather event
int rand_weather() {
  double p = rand01();
  if (p < PROB_RAIN) {
    return 1;  // Rain
  } else if (p < PROB_RAIN + PROB_SNOW) {
    return 2;  // Snow
  } else if (p < PROB_RAIN + PROB_SNOW + PROB_THUNDERSTORM) {
    return 3;  // Thunderstorm
  } else {
    return 0;  // No weather event
  }
}

// Simulate the weather for a given number of days
void simulate_weather(int num_days) {
  int i;
  int weather[num_days];

  // Generate the weather for each day
  for (i = 0; i < num_days; i++) {
    weather[i] = rand_weather();
  }

  // Print the weather for each day
  for (i = 0; i < num_days; i++) {
    switch (weather[i]) {
      case 0:
        printf("Day %d: No weather event\n", i + 1);
        break;
      case 1:
        printf("Day %d: Rain\n", i + 1);
        break;
      case 2:
        printf("Day %d: Snow\n", i + 1);
        break;
      case 3:
        printf("Day %d: Thunderstorm\n", i + 1);
        break;
    }
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the weather for 365 days
  simulate_weather(NUM_DAYS);

  return 0;
}