//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

double temperature[WIDTH][HEIGHT];
double humidity[WIDTH][HEIGHT];
double wind_speed[WIDTH][HEIGHT];
double wind_direction[WIDTH][HEIGHT];

void initialize_weather() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      temperature[i][j] = (rand() % 10) + 10;
      humidity[i][j] = (rand() % 20) + 20;
      wind_speed[i][j] = (rand() % 10) + 5;
      wind_direction[i][j] = (rand() % 360);
    }
  }
}

void update_weather() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      // Update temperature
      temperature[i][j] += (rand() % 3) - 1;

      // Update humidity
      humidity[i][j] += (rand() % 3) - 1;

      // Update wind speed
      wind_speed[i][j] += (rand() % 3) - 1;

      // Update wind direction
      wind_direction[i][j] += (rand() % 10) - 5;
    }
  }
}

void print_weather() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      printf("Temperature: %.2f, Humidity: %.2f, Wind Speed: %.2f, Wind Direction: %.2f\n", temperature[i][j], humidity[i][j], wind_speed[i][j], wind_direction[i][j]);
    }
  }
}

int main() {
  srand(time(NULL));

  initialize_weather();

  for (int i = 0; i < 10; i++) {
    update_weather();
    print_weather();
  }

  return 0;
}