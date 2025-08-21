//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the weather types
typedef enum {
  SUNNY,
  CLOUDY,
  RAINY,
  SNOWY
} WeatherType;

// Define the temperature range
#define MIN_TEMP -20
#define MAX_TEMP 40

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the precipitation range
#define MIN_PRECIPITATION 0
#define MAX_PRECIPITATION 100

// Define the time step
#define TIME_STEP 1

// Create a weather simulation structure
typedef struct {
  WeatherType weather_type;
  int temperature;
  int humidity;
  int wind_speed;
  int precipitation;
} WeatherSimulation;

// Create a function to generate a random weather simulation
WeatherSimulation generate_weather_simulation() {
  // Create a new weather simulation
  WeatherSimulation weather_simulation;

  // Generate a random weather type
  weather_simulation.weather_type = rand() % 4;

  // Generate a random temperature
  weather_simulation.temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Generate a random humidity
  weather_simulation.humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

  // Generate a random wind speed
  weather_simulation.wind_speed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;

  // Generate a random precipitation
  weather_simulation.precipitation = rand() % (MAX_PRECIPITATION - MIN_PRECIPITATION + 1) + MIN_PRECIPITATION;

  // Return the weather simulation
  return weather_simulation;
}

// Create a function to print a weather simulation
void print_weather_simulation(WeatherSimulation weather_simulation) {
  // Print the weather type
  switch (weather_simulation.weather_type) {
    case SUNNY:
      printf("Weather: Sunny\n");
      break;
    case CLOUDY:
      printf("Weather: Cloudy\n");
      break;
    case RAINY:
      printf("Weather: Rainy\n");
      break;
    case SNOWY:
      printf("Weather: Snowy\n");
      break;
  }

  // Print the temperature
  printf("Temperature: %d degrees Celsius\n", weather_simulation.temperature);

  // Print the humidity
  printf("Humidity: %d%%\n", weather_simulation.humidity);

  // Print the wind speed
  printf("Wind speed: %d km/h\n", weather_simulation.wind_speed);

  // Print the precipitation
  printf("Precipitation: %d mm\n", weather_simulation.precipitation);
}

// Create a function to simulate the weather
void simulate_weather(WeatherSimulation* weather_simulation, int num_time_steps) {
  // Iterate over the time steps
  for (int i = 0; i < num_time_steps; i++) {
    // Update the weather simulation
    weather_simulation->temperature += rand() % 3 - 1;
    weather_simulation->humidity += rand() % 3 - 1;
    weather_simulation->wind_speed += rand() % 3 - 1;
    weather_simulation->precipitation += rand() % 3 - 1;

    // Print the weather simulation
    print_weather_simulation(*weather_simulation);

    // Wait for the next time step
    sleep(TIME_STEP);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random weather simulation
  WeatherSimulation weather_simulation = generate_weather_simulation();

  // Print the initial weather simulation
  print_weather_simulation(weather_simulation);

  // Simulate the weather for 10 time steps
  simulate_weather(&weather_simulation, 10);

  return 0;
}