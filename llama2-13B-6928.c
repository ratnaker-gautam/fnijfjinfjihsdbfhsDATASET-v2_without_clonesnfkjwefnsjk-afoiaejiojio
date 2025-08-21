//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP 0

// Global variables
int current_temp = 0;
int high_temp = 0;
int low_temp = 0;
int rain_chance = 0;
int cloud_cover = 0;

// Function prototypes
void update_weather();
void display_weather();

int main() {
  srand(time(NULL));

  while (1) {
    update_weather();
    display_weather();

    // Wait for a key press
    printf("Press any key to continue...");
    getchar();
  }

  return 0;
}

// Update weather function
void update_weather() {
  // Generate random weather conditions
  current_temp = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
  high_temp = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
  low_temp = rand() % (MAX_TEMP - MIN_TEMP) + MIN_TEMP;
  rain_chance = rand() % 10;
  cloud_cover = rand() % 10;

  // Update weather display
  display_weather();
}

// Display weather function
void display_weather() {
  printf("Current temperature: %d\n", current_temp);
  printf("High temperature: %d\n", high_temp);
  printf("Low temperature: %d\n", low_temp);
  printf("Rain chance: %d%%\n", rain_chance);
  printf("Cloud cover: %d%%\n", cloud_cover);

  // Add retro style weather symbols
  printf("🌡️"); // current temperature symbol
  printf("🌡️"); // high temperature symbol
  printf("🌡️"); // low temperature symbol
  printf("☔️"); // rain chance symbol
  printf("🌫️"); // cloud cover symbol
}