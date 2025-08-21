//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP 0

// Retro-style weather simulation variables
int current_temp = 15;
int high_temp = 25;
int low_temp = 10;
int rain = 0;
int thunderstorm = 0;

// Function to simulate weather conditions
void simulate_weather() {
  // Update temperature
  if (current_temp < high_temp) {
    current_temp += 2;
  } else if (current_temp > low_temp) {
    current_temp -= 2;
  }

  // Check for rain and thunderstorms
  if (rand() % 100 < 50) {
    rain = 1;
  } else {
    rain = 0;
  }

  if (rand() % 100 < 20) {
    thunderstorm = 1;
  } else {
    thunderstorm = 0;
  }
}

int main() {
  // Initialize weather conditions
  current_temp = 15;
  high_temp = 25;
  low_temp = 10;
  rain = 0;
  thunderstorm = 0;

  // Simulate weather conditions for 5 days
  for (int i = 0; i < 5; i++) {
    simulate_weather();
    printf("Day %d: Temperature: %d\n", i + 1, current_temp);
    if (rain) {
      printf("Rainy day! 🌧️\n");
    } else {
      printf("Sunny day! ☀️\n");
    }
    if (thunderstorm) {
      printf("Thunderstorm warning! 🌪️\n");
    }
  }

  return 0;
}