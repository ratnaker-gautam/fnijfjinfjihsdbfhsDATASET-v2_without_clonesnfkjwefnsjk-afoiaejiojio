//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

// The weather grid
int weather[WIDTH][HEIGHT];

// The temperature grid
float temperature[WIDTH][HEIGHT];

// The humidity grid
float humidity[WIDTH][HEIGHT];

// The wind speed grid
float windSpeed[WIDTH][HEIGHT];

// The wind direction grid
float windDirection[WIDTH][HEIGHT];

// Initialize the weather grid
void initWeather() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      weather[i][j] = rand() % 4;
    }
  }
}

// Initialize the temperature grid
void initTemperature() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      temperature[i][j] = (float)(rand() % 100) / 100.0;
    }
  }
}

// Initialize the humidity grid
void initHumidity() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      humidity[i][j] = (float)(rand() % 100) / 100.0;
    }
  }
}

// Initialize the wind speed grid
void initWindSpeed() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      windSpeed[i][j] = (float)(rand() % 100) / 100.0;
    }
  }
}

// Initialize the wind direction grid
void initWindDirection() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      windDirection[i][j] = (float)(rand() % 360) / 360.0;
    }
  }
}

// Update the weather grid
void updateWeather() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      weather[i][j] = (weather[i][j] + 1) % 4;
    }
  }
}

// Update the temperature grid
void updateTemperature() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      temperature[i][j] += (float)(rand() % 10) / 100.0;
    }
  }
}

// Update the humidity grid
void updateHumidity() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      humidity[i][j] += (float)(rand() % 10) / 100.0;
    }
  }
}

// Update the wind speed grid
void updateWindSpeed() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      windSpeed[i][j] += (float)(rand() % 10) / 100.0;
    }
  }
}

// Update the wind direction grid
void updateWindDirection() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      windDirection[i][j] += (float)(rand() % 10) / 100.0;
    }
  }
}

// Print the weather grid
void printWeather() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      switch (weather[i][j]) {
        case 0:
          printf(" ");
          break;
        case 1:
          printf(".");
          break;
        case 2:
          printf("o");
          break;
        case 3:
          printf("#");
          break;
      }
    }
    printf("\n");
  }
}

// Print the temperature grid
void printTemperature() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%.2f ", temperature[i][j]);
    }
    printf("\n");
  }
}

// Print the humidity grid
void printHumidity() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%.2f ", humidity[i][j]);
    }
    printf("\n");
  }
}

// Print the wind speed grid
void printWindSpeed() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%.2f ", windSpeed[i][j]);
    }
    printf("\n");
  }
}

// Print the wind direction grid
void printWindDirection() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("%.2f ", windDirection[i][j]);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the weather grid
  initWeather();

  // Initialize the temperature grid
  initTemperature();

  // Initialize the humidity grid
  initHumidity();

  // Initialize the wind speed grid
  initWindSpeed();

  // Initialize the wind direction grid
  initWindDirection();

  // Update the weather grid
  updateWeather();

  // Update the temperature grid
  updateTemperature();

  // Update the humidity grid
  updateHumidity();

  // Update the wind speed grid
  updateWindSpeed();

  // Update the wind direction grid
  updateWindDirection();

  // Print the weather grid
  printWeather();

  // Print the temperature grid
  printTemperature();

  // Print the humidity grid
  printHumidity();

  // Print the wind speed grid
  printWindSpeed();

  // Print the wind direction grid
  printWindDirection();

  return 0;
}