//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

// Cloud types
typedef enum {
  CLEAR,
  FEW_CLOUDS,
  SCATTERED_CLOUDS,
  BROKEN_CLOUDS,
  OVERCAST
} CloudType;

// Weather conditions
typedef enum {
  SUNNY,
  PARTLY_CLOUDY,
  CLOUDY,
  RAIN,
  SNOW
} WeatherCondition;

// Weather data structure
typedef struct {
  CloudType clouds;
  WeatherCondition condition;
  int temperature;
  int humidity;
  int wind_speed;
  int wind_direction;
} WeatherData;

// Generate a random weather condition
WeatherCondition generate_weather_condition() {
  int r = rand() % 5;
  switch (r) {
  case 0:
    return SUNNY;
  case 1:
    return PARTLY_CLOUDY;
  case 2:
    return CLOUDY;
  case 3:
    return RAIN;
  case 4:
    return SNOW;
  default:
    return SUNNY;
  }
}

// Generate a random cloud type
CloudType generate_cloud_type() {
  int r = rand() % 5;
  switch (r) {
  case 0:
    return CLEAR;
  case 1:
    return FEW_CLOUDS;
  case 2:
    return SCATTERED_CLOUDS;
  case 3:
    return BROKEN_CLOUDS;
  case 4:
    return OVERCAST;
  default:
    return CLEAR;
  }
}

// Generate a random temperature
int generate_temperature() {
  int t = rand() % 40;
  t += -20;
  return t;
}

// Generate a random humidity
int generate_humidity() {
  int h = rand() % 100;
  return h;
}

// Generate a random wind speed
int generate_wind_speed() {
  int s = rand() % 20;
  return s;
}

// Generate a random wind direction
int generate_wind_direction() {
  int d = rand() % 360;
  return d;
}

// Generate a random weather data
WeatherData generate_weather_data() {
  WeatherData weather;
  weather.clouds = generate_cloud_type();
  weather.condition = generate_weather_condition();
  weather.temperature = generate_temperature();
  weather.humidity = generate_humidity();
  weather.wind_speed = generate_wind_speed();
  weather.wind_direction = generate_wind_direction();
  return weather;
}

// Print the weather data
void print_weather_data(WeatherData weather) {
  printf("Clouds: %s\n", weather.clouds == CLEAR ? "Clear" : weather.clouds == FEW_CLOUDS ? "Few clouds" : weather.clouds == SCATTERED_CLOUDS ? "Scattered clouds" : weather.clouds == BROKEN_CLOUDS ? "Broken clouds" : "Overcast");
  printf("Condition: %s\n", weather.condition == SUNNY ? "Sunny" : weather.condition == PARTLY_CLOUDY ? "Partly cloudy" : weather.condition == CLOUDY ? "Cloudy" : weather.condition == RAIN ? "Rain" : "Snow");
  printf("Temperature: %d°C\n", weather.temperature);
  printf("Humidity: %d%%\n", weather.humidity);
  printf("Wind speed: %d km/h\n", weather.wind_speed);
  printf("Wind direction: %d°\n", weather.wind_direction);
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate a random weather data
  WeatherData weather = generate_weather_data();

  // Print the weather data
  print_weather_data(weather);

  return 0;
}