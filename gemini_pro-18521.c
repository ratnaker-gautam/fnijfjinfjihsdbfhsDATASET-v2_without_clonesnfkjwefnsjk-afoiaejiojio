//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather conditions
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

// Define the temperature range
#define MIN_TEMP 0
#define MAX_TEMP 100

// Define the humidity range
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100

// Define the wind speed range
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 100

// Define the weather simulation parameters
#define NUM_DAYS 30
#define NUM_HOURS_PER_DAY 24

// Create a function to generate a random weather condition
int generate_weather_condition() {
  // Generate a random number between 0 and 3
  int random_number = rand() % 4;

  // Return the weather condition based on the random number
  switch (random_number) {
    case 0:
      return SUNNY;
    case 1:
      return CLOUDY;
    case 2:
      return RAINY;
    case 3:
      return SNOWY;
    default:
      return -1;
  }
}

// Create a function to generate a random temperature
int generate_temperature() {
  // Generate a random number between MIN_TEMP and MAX_TEMP
  int random_number = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;

  // Return the temperature
  return random_number;
}

// Create a function to generate a random humidity
int generate_humidity() {
  // Generate a random number between MIN_HUMIDITY and MAX_HUMIDITY
  int random_number = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;

  // Return the humidity
  return random_number;
}

// Create a function to generate a random wind speed
int generate_wind_speed() {
  // Generate a random number between MIN_WIND_SPEED and MAX_WIND_SPEED
  int random_number = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;

  // Return the wind speed
  return random_number;
}

// Create a function to print the weather simulation results
void print_weather_simulation_results(int weather_conditions[], int temperatures[], int humidities[], int wind_speeds[]) {
  // Print the header
  printf("Day\tWeather\tTemperature\tHumidity\tWind Speed\n");

  // Print the weather simulation results for each day
  for (int i = 0; i < NUM_DAYS; i++) {
    printf("%d\t", i + 1);

    // Print the weather condition
    switch (weather_conditions[i]) {
      case SUNNY:
        printf("Sunny\t");
        break;
      case CLOUDY:
        printf("Cloudy\t");
        break;
      case RAINY:
        printf("Rainy\t");
        break;
      case SNOWY:
        printf("Snowy\t");
        break;
      default:
        printf("Unknown\t");
        break;
    }

    // Print the temperature
    printf("%d\t", temperatures[i]);

    // Print the humidity
    printf("%d\t", humidities[i]);

    // Print the wind speed
    printf("%d\n", wind_speeds[i]);
  }
}

// Create a main function to run the weather simulation
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Create arrays to store the weather conditions, temperatures, humidities, and wind speeds
  int weather_conditions[NUM_DAYS];
  int temperatures[NUM_DAYS];
  int humidities[NUM_DAYS];
  int wind_speeds[NUM_DAYS];

  // Generate the weather conditions, temperatures, humidities, and wind speeds for each day
  for (int i = 0; i < NUM_DAYS; i++) {
    weather_conditions[i] = generate_weather_condition();
    temperatures[i] = generate_temperature();
    humidities[i] = generate_humidity();
    wind_speeds[i] = generate_wind_speed();
  }

  // Print the weather simulation results
  print_weather_simulation_results(weather_conditions, temperatures, humidities, wind_speeds);

  return 0;
}