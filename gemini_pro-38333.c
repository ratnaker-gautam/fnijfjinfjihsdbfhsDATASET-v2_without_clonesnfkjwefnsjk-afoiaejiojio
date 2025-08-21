//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define WIDTH 10
#define HEIGHT 10
#define MAX_TEMPERATURE 100
#define MIN_TEMPERATURE 0

// Function prototypes
void generate_weather(int width, int height, int weather[][height]);
void print_weather(int width, int height, int weather[][height]);
void update_weather(int width, int height, int weather[][height]);

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the initial weather conditions
  int weather[WIDTH][HEIGHT];
  generate_weather(WIDTH, HEIGHT, weather);

  // Print the initial weather conditions
  printf("Initial weather conditions:\n");
  print_weather(WIDTH, HEIGHT, weather);

  // Update the weather conditions 10 times
  for (int i = 0; i < 10; i++) {
    update_weather(WIDTH, HEIGHT, weather);
  }

  // Print the final weather conditions
  printf("Final weather conditions:\n");
  print_weather(WIDTH, HEIGHT, weather);

  return 0;
}

// Generate the initial weather conditions
void generate_weather(int width, int height, int weather[][height]) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      weather[i][j] = rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1) + MIN_TEMPERATURE;
    }
  }
}

// Print the weather conditions
void print_weather(int width, int height, int weather[][height]) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      printf("%d ", weather[i][j]);
    }
    printf("\n");
  }
}

// Update the weather conditions
void update_weather(int width, int height, int weather[][height]) {
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      // Get the average temperature of the neighboring cells
      int avg_temperature = 0;
      if (i > 0) {
        avg_temperature += weather[i - 1][j];
      }
      if (i < width - 1) {
        avg_temperature += weather[i + 1][j];
      }
      if (j > 0) {
        avg_temperature += weather[i][j - 1];
      }
      if (j < height - 1) {
        avg_temperature += weather[i][j + 1];
      }
      avg_temperature /= 4;

      // Update the temperature of the current cell
      weather[i][j] = (weather[i][j] + avg_temperature) / 2;
    }
  }
}