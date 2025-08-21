//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Seeding the random number generator
  srand(time(NULL));

  // Global weather variables (temperature, humidity, wind speed)
  float temperature;
  float humidity;
  float windSpeed;

  // Update weather function
  void updateWeather() {
    // Randomly generate new weather conditions
    temperature = ((float)rand() / RAND_MAX) * 100 - 50;
    humidity = ((float)rand() / RAND_MAX) * 100;
    windSpeed = ((float)rand() / RAND_MAX) * 100;
  }

  // Display weather function
  void displayWeather() {
    printf("Current weather conditions:\n");
    printf("Temperature: %.1f degrees Celsius\n", temperature);
    printf("Humidity: %.1f%%\n", humidity);
    printf("Wind speed: %.1f km/h\n", windSpeed);
  }

  // Initialize weather conditions
  updateWeather();

  // Main weather loop
  while (1) {
    // Update weather conditions every second
    sleep(1);
    updateWeather();

    // Display weather conditions
    displayWeather();

    // Check for user input
    char input;
    printf("Press 'q' to quit: ");
    scanf(" %c", &input);
    if (input == 'q') {
      break;
    }
  }

  return 0;
}