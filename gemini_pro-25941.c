//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables to store the current weather conditions
int temperature;
int humidity;
int windSpeed;
int precipitation;

// Function to generate random weather conditions
void generateWeather() {
  srand(time(NULL));

  // Generate a random temperature between -20 and 40 degrees Celsius
  temperature = (rand() % 60) - 20;

  // Generate a random humidity between 0 and 100%
  humidity = rand() % 100;

  // Generate a random wind speed between 0 and 100 km/h
  windSpeed = rand() % 100;

  // Generate a random precipitation value between 0 and 100%
  precipitation = rand() % 100;
}

// Function to print the current weather conditions
void printWeather() {
  printf("Current Weather Conditions:\n");
  printf("Temperature: %d degrees Celsius\n", temperature);
  printf("Humidity: %d%%\n", humidity);
  printf("Wind Speed: %d km/h\n", windSpeed);
  printf("Precipitation: %d%%\n", precipitation);
}

// Main function
int main() {
  // Generate the initial weather conditions
  generateWeather();

  // Print the initial weather conditions
  printWeather();

  // Run the weather simulation for 10 days
  for (int i = 0; i < 10; i++) {
    // Generate new weather conditions
    generateWeather();

    // Print the new weather conditions
    printWeather();

    // Wait for 1 second before generating the next set of weather conditions
    sleep(1);
  }

  return 0;
}