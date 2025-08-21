//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the weather data structure
typedef struct {
  double temperature;
  double humidity;
  double pressure;
  double wind_speed;
  double wind_direction;
} weather_data;

// Define the weather simulation function
void weather_simulation(weather_data *weather, int num_days) {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the weather for each day
  for (int i = 0; i < num_days; i++) {
    // Generate a random temperature between -10 and 40 degrees Celsius
    weather[i].temperature = -10 + (40 + 10) * ((double)rand() / (RAND_MAX));

    // Generate a random humidity between 0 and 100%
    weather[i].humidity = (100 + 1) * ((double)rand() / (RAND_MAX));

    // Generate a random pressure between 950 and 1050 hPa
    weather[i].pressure = 950 + (1050 - 950) * ((double)rand() / (RAND_MAX));

    // Generate a random wind speed between 0 and 10 m/s
    weather[i].wind_speed = (10 + 1) * ((double)rand() / (RAND_MAX));

    // Generate a random wind direction between 0 and 360 degrees
    weather[i].wind_direction = (360 + 1) * ((double)rand() / (RAND_MAX));
  }
}

// Define the main function
int main() {
  // Create an array of weather data for 30 days
  weather_data weather[30];

  // Simulate the weather for 30 days
  weather_simulation(weather, 30);

  // Print the weather data to the console
  for (int i = 0; i < 30; i++) {
    printf("Day %d:\n", i + 1);
    printf("  Temperature: %.1f degrees Celsius\n", weather[i].temperature);
    printf("  Humidity: %.1f%%\n", weather[i].humidity);
    printf("  Pressure: %.1f hPa\n", weather[i].pressure);
    printf("  Wind speed: %.1f m/s\n", weather[i].wind_speed);
    printf("  Wind direction: %.1f degrees\n", weather[i].wind_direction);
    printf("\n");
  }

  return 0;
}