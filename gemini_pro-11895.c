//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Initialize the weather simulation
void init_weather(int *weather, int size) {
  for (int i = 0; i < size; i++) {
    weather[i] = rand() % 4; // 0: sunny, 1: cloudy, 2: rainy, 3: stormy
  }
}

// Print the weather simulation
void print_weather(int *weather, int size) {
  for (int i = 0; i < size; i++) {
    switch (weather[i]) {
      case 0:
        printf("Sunny");
        break;
      case 1:
        printf("Cloudy");
        break;
      case 2:
        printf("Rainy");
        break;
      case 3:
        printf("Stormy");
        break;
    }
    if (i < size - 1) {
      printf(", ");
    }
  }
  printf("\n");
}

// Update the weather simulation
void update_weather(int *weather, int size) {
  for (int i = 0; i < size; i++) {
    int new_weather = rand() % 4;
    if (new_weather == weather[i]) {
      continue;
    }
    weather[i] = new_weather;
  }
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Initialize the weather simulation
  int weather[10];
  init_weather(weather, 10);

  // Print the initial weather
  printf("Initial weather: ");
  print_weather(weather, 10);

  // Update the weather simulation 10 times
  for (int i = 0; i < 10; i++) {
    update_weather(weather, 10);
  }

  // Print the updated weather
  printf("Updated weather: ");
  print_weather(weather, 10);

  return 0;
}