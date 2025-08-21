//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  SNOWY,
  WINDY
} weather_condition_t;

// Define the weather simulation structure
typedef struct {
  weather_condition_t condition;
  int temperature;
  int humidity;
  int wind_speed;
} weather_simulation_t;

// Initialize the weather simulation
void init_weather_simulation(weather_simulation_t *simulation) {
  // Set the initial weather condition
  simulation->condition = SUNNY;

  // Set the initial temperature, humidity, and wind speed
  simulation->temperature = 20;
  simulation->humidity = 50;
  simulation->wind_speed = 10;
}

// Update the weather simulation
void update_weather_simulation(weather_simulation_t *simulation) {
  // Randomly change the weather condition
  int random_number = rand() % 5;
  simulation->condition = random_number;

  // Randomly change the temperature, humidity, and wind speed
  simulation->temperature += rand() % 5 - 2;
  simulation->humidity += rand() % 5 - 2;
  simulation->wind_speed += rand() % 5 - 2;
}

// Print the weather simulation
void print_weather_simulation(weather_simulation_t *simulation) {
  // Print the weather condition
  printf("Weather condition: ");
  switch (simulation->condition) {
    case SUNNY:
      printf("Sunny");
      break;
    case CLOUDY:
      printf("Cloudy");
      break;
    case RAINY:
      printf("Rainy");
      break;
    case SNOWY:
      printf("Snowy");
      break;
    case WINDY:
      printf("Windy");
      break;
  }

  // Print the temperature, humidity, and wind speed
  printf("\nTemperature: %d degrees Celsius\n", simulation->temperature);
  printf("Humidity: %d percent\n", simulation->humidity);
  printf("Wind speed: %d kilometers per hour\n", simulation->wind_speed);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the weather simulation
  weather_simulation_t simulation;
  init_weather_simulation(&simulation);

  // Update the weather simulation 10 times
  for (int i = 0; i < 10; i++) {
    update_weather_simulation(&simulation);
  }

  // Print the weather simulation
  print_weather_simulation(&simulation);

  return 0;
}