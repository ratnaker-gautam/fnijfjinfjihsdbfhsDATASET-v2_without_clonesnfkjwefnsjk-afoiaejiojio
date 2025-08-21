//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 24

// Declare global variables
int rain = 0;
int cloudy = 0;
int sunny = 0;
int wind = 0;
int temperature = 0;
int humidity = 0;

// Function to generate random weather conditions
void generate_weather() {
  srand(time(NULL));
  
  // Rain
  if (rand() % 100 < 50) {
    rain = 1;
  } else {
    rain = 0;
  }
  
  // Cloudy
  if (rand() % 100 < 75) {
    cloudy = 1;
  } else {
    cloudy = 0;
  }
  
  // Sunny
  if (rand() % 100 < 25) {
    sunny = 1;
  } else {
    sunny = 0;
  }
  
  // Wind
  if (rand() % 100 < 50) {
    wind = 1;
  } else {
    wind = 0;
  }
  
  // Temperature
  temperature = (rand() % 100) - 50;
  temperature = temperature * 10 / 100;
  
  // Humidity
  humidity = (rand() % 100) - 50;
  humidity = humidity * 10 / 100;
}

// Function to print weather conditions
void print_weather() {
  printf("Weather Conditions:\n");
  printf("Temperature: %d°C (%d°F)\n", temperature, temperature * 9/5 + 32);
  printf("Humidity: %d%%\n", humidity);
  if (rain) {
    printf("Rainy\n");
  } else {
    printf("Sunny\n");
  }
  if (cloudy) {
    printf("Cloudy\n");
  } else {
    printf("Clear\n");
  }
  if (wind) {
    printf("Windy\n");
  } else {
    printf("Calm\n");
  }
}

int main() {
  srand(time(NULL));
  
  // Generate weather conditions
  generate_weather();
  
  // Print weather conditions
  print_weather();
  
  return 0;
}