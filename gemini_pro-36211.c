//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// The weather grid
int grid[WIDTH][HEIGHT];

// The current weather conditions
int temperature;
int humidity;
int windSpeed;
int precipitation;

// Initialize the weather grid
void initGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = 0;
    }
  }
}

// Generate a new set of weather conditions
void generateWeather() {
  // The temperature will fluctuate between -20 and 40 degrees Celsius
  temperature = rand() % 61 - 20;

  // The humidity will fluctuate between 0 and 100%
  humidity = rand() % 101;

  // The wind speed will fluctuate between 0 and 100 km/h
  windSpeed = rand() % 101;

  // The precipitation will fluctuate between 0 and 100%
  precipitation = rand() % 101;
}

// Update the weather grid
void updateGrid() {
  // The temperature will spread to adjacent cells
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] += (temperature - grid[i][j]) / 10;
    }
  }

  // The humidity will spread to adjacent cells
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] += (humidity - grid[i][j]) / 10;
    }
  }

  // The wind speed will spread to adjacent cells
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] += (windSpeed - grid[i][j]) / 10;
    }
  }

  // The precipitation will spread to adjacent cells
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] += (precipitation - grid[i][j]) / 10;
    }
  }
}

// Draw the weather grid
void drawGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (grid[i][j] < 0) {
        printf(" ");
      } else if (grid[i][j] < 10) {
        printf(".");
      } else if (grid[i][j] < 20) {
        printf("-");
      } else if (grid[i][j] < 30) {
        printf("=");
      } else if (grid[i][j] < 40) {
        printf("+");
      } else if (grid[i][j] < 50) {
        printf("*");
      } else if (grid[i][j] < 60) {
        printf("#");
      } else if (grid[i][j] < 70) {
        printf("@");
      } else if (grid[i][j] < 80) {
        printf("%");
      } else if (grid[i][j] < 90) {
        printf("&");
      } else {
        printf("$");
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the weather grid
  initGrid();

  // Generate the initial weather conditions
  generateWeather();

  // Update the weather grid
  updateGrid();

  // Draw the weather grid
  drawGrid();

  return 0;
}