//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define CLEAR 0
#define RAIN 1
#define SNOW 2
#define WIND 3
#define FOG 4
#define SANDSTORM 5

// Define the probability of each weather condition
#define CLEAR_PROB 0.4
#define RAIN_PROB 0.3
#define SNOW_PROB 0.2
#define WIND_PROB 0.1
#define FOG_PROB 0.05
#define SANDSTORM_PROB 0.01

// Define the impact of each weather condition on visibility
#define CLEAR_VISIBILITY 100
#define RAIN_VISIBILITY 50
#define SNOW_VISIBILITY 25
#define WIND_VISIBILITY 10
#define FOG_VISIBILITY 5
#define SANDSTORM_VISIBILITY 1

// Define the impact of each weather condition on movement speed
#define CLEAR_MOVEMENT 100
#define RAIN_MOVEMENT 75
#define SNOW_MOVEMENT 50
#define WIND_MOVEMENT 25
#define FOG_MOVEMENT 10
#define SANDSTORM_MOVEMENT 5

// Define the impact of each weather condition on health
#define CLEAR_HEALTH 100
#define RAIN_HEALTH 95
#define SNOW_HEALTH 90
#define WIND_HEALTH 85
#define FOG_HEALTH 80
#define SANDSTORM_HEALTH 75

// Define the number of days to simulate
#define NUM_DAYS 100

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the weather conditions
  int weather = CLEAR;

  // Initialize the visibility
  int visibility = CLEAR_VISIBILITY;

  // Initialize the movement speed
  int movement = CLEAR_MOVEMENT;

  // Initialize the health
  int health = CLEAR_HEALTH;

  // Simulate the weather for the specified number of days
  for (int i = 0; i < NUM_DAYS; i++) {
    // Generate a random number to determine the weather condition
    int r = rand() % 100;

    // Update the weather condition
    if (r < CLEAR_PROB * 100) {
      weather = CLEAR;
    } else if (r < (CLEAR_PROB + RAIN_PROB) * 100) {
      weather = RAIN;
    } else if (r < (CLEAR_PROB + RAIN_PROB + SNOW_PROB) * 100) {
      weather = SNOW;
    } else if (r < (CLEAR_PROB + RAIN_PROB + SNOW_PROB + WIND_PROB) * 100) {
      weather = WIND;
    } else if (r < (CLEAR_PROB + RAIN_PROB + SNOW_PROB + WIND_PROB + FOG_PROB) * 100) {
      weather = FOG;
    } else {
      weather = SANDSTORM;
    }

    // Update the visibility
    switch (weather) {
      case CLEAR:
        visibility = CLEAR_VISIBILITY;
        break;
      case RAIN:
        visibility = RAIN_VISIBILITY;
        break;
      case SNOW:
        visibility = SNOW_VISIBILITY;
        break;
      case WIND:
        visibility = WIND_VISIBILITY;
        break;
      case FOG:
        visibility = FOG_VISIBILITY;
        break;
      case SANDSTORM:
        visibility = SANDSTORM_VISIBILITY;
        break;
    }

    // Update the movement speed
    switch (weather) {
      case CLEAR:
        movement = CLEAR_MOVEMENT;
        break;
      case RAIN:
        movement = RAIN_MOVEMENT;
        break;
      case SNOW:
        movement = SNOW_MOVEMENT;
        break;
      case WIND:
        movement = WIND_MOVEMENT;
        break;
      case FOG:
        movement = FOG_MOVEMENT;
        break;
      case SANDSTORM:
        movement = SANDSTORM_MOVEMENT;
        break;
    }

    // Update the health
    switch (weather) {
      case CLEAR:
        health = CLEAR_HEALTH;
        break;
      case RAIN:
        health = RAIN_HEALTH;
        break;
      case SNOW:
        health = SNOW_HEALTH;
        break;
      case WIND:
        health = WIND_HEALTH;
        break;
      case FOG:
        health = FOG_HEALTH;
        break;
      case SANDSTORM:
        health = SANDSTORM_HEALTH;
        break;
    }

    // Print the weather conditions
    printf("Day %d: ", i + 1);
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
      case WIND:
        printf("Wind");
        break;
      case FOG:
        printf("Fog");
        break;
      case SANDSTORM:
        printf("Sandstorm");
        break;
    }
    printf("\n");

    // Print the visibility
    printf("Visibility: %d%%\n", visibility);

    // Print the movement speed
    printf("Movement speed: %d%%\n", movement);

    // Print the health
    printf("Health: %d%%\n", health);

    // Print a newline
    printf("\n");
  }

  return 0;
}