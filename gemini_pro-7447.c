//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of days to simulate
#define DAYS 365

// Define the minimum and maximum temperature values
#define MIN_TEMP -10
#define MAX_TEMP 40

// Define the probability of a rainy day
#define RAIN_PROB 0.3

// Define the probability of a windy day
#define WIND_PROB 0.2

// Define the probability of a sunny day
#define SUNNY_PROB 0.5

// Function to generate a random temperature value
int get_temperature() {
  return (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
}

// Function to generate a random boolean value
int get_boolean() {
  return (rand() % 2);
}

// Function to print the weather report
void print_weather_report(int day, int temperature, int rain, int wind, int sunny) {
  printf("Day %d: Temperature: %d, Rain: %d, Wind: %d, Sunny: %d\n", day, temperature, rain, wind, sunny);
}

// Function to simulate the weather for a single day
void simulate_weather(int day) {
  // Get the temperature
  int temperature = get_temperature();

  // Get the rain status
  int rain = get_boolean();

  // Get the wind status
  int wind = get_boolean();

  // Get the sunny status
  int sunny = get_boolean();

  // Print the weather report
  print_weather_report(day, temperature, rain, wind, sunny);
}

// Function to simulate the weather for a number of days
void simulate_weather_for_days(int days) {
  // Loop through the days
  for (int i = 0; i < days; i++) {
    // Simulate the weather for the day
    simulate_weather(i + 1);
  }
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Simulate the weather for a number of days
  simulate_weather_for_days(DAYS);

  return 0;
}