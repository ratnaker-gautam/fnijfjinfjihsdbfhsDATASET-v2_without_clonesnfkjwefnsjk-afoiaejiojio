//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of days in the simulation
#define NUM_DAYS 30

// Define the minimum and maximum temperature
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the probability of rain
#define PROB_RAIN 0.3

// Define the probability of snow
#define PROB_SNOW 0.1

// Define the probability of a thunderstorm
#define PROB_THUNDERSTORM 0.05

// Define the probability of a hurricane
#define PROB_HURRICANE 0.01

// Define the probability of a tornado
#define PROB_TORNADO 0.001

// Define the probability of an earthquake
#define PROB_EARTHQUAKE 0.0001

// Define the probability of a volcanic eruption
#define PROB_VOLCANIC_ERUPTION 0.00001

// Generate a random number between 0 and 1
double rand01() {
  return (double)rand() / RAND_MAX;
}

// Generate a random temperature between MIN_TEMP and MAX_TEMP
int rand_temp() {
  return MIN_TEMP + (rand01() * (MAX_TEMP - MIN_TEMP));
}

// Generate a random weather event
char *rand_weather() {
  double r = rand01();
  if (r < PROB_RAIN) {
    return "rain";
  } else if (r < PROB_SNOW) {
    return "snow";
  } else if (r < PROB_THUNDERSTORM) {
    return "thunderstorm";
  } else if (r < PROB_HURRICANE) {
    return "hurricane";
  } else if (r < PROB_TORNADO) {
    return "tornado";
  } else if (r < PROB_EARTHQUAKE) {
    return "earthquake";
  } else if (r < PROB_VOLCANIC_ERUPTION) {
    return "volcanic eruption";
  } else {
    return "clear";
  }
}

// Print the weather forecast for the next NUM_DAYS days
void print_forecast() {
  for (int i = 0; i < NUM_DAYS; i++) {
    int temp = rand_temp();
    char *weather = rand_weather();
    printf("Day %d: %d degrees, %s\n", i + 1, temp, weather);
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Print the weather forecast
  print_forecast();

  return 0;
}