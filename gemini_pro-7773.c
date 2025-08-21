//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// define the struct for weather data
typedef struct weather_data {
  float temperature;
  float humidity;
  float pressure;
  float wind_speed;
  float wind_direction;
  char *description;
} weather_data;

// define the function to generate random weather data
weather_data generate_random_weather_data() {
  weather_data data;
  data.temperature = (float)(rand() % 30) + 5;
  data.humidity = (float)(rand() % 40) + 5;
  data.pressure = (float)(rand() % 100) + 90;
  data.wind_speed = (float)(rand() % 10) + 5;
  data.wind_direction = (float)(rand() % 360);
  data.description = "Partly cloudy";
  return data;
}

// define the function to print weather data
void print_weather_data(weather_data data) {
  printf("Temperature: %f degrees Celsius\n", data.temperature);
  printf("Humidity: %f percent\n", data.humidity);
  printf("Pressure: %f kilopascals\n", data.pressure);
  printf("Wind speed: %f meters per second\n", data.wind_speed);
  printf("Wind direction: %f degrees\n", data.wind_direction);
  printf("Description: %s\n", data.description);
}

// main function
int main() {
  // initialize the random number generator
  srand(time(NULL));

  // generate some random weather data
  weather_data data = generate_random_weather_data();

  // print the weather data
  print_weather_data(data);

  return 0;
}