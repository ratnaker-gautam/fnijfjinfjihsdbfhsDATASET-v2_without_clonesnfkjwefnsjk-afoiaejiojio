//GEMINI-pro DATASET v1.0 Category: Weather simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURE 40
#define MIN_TEMPERATURE -10
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 120
#define MIN_WIND_SPEED 0
#define MAX_RAINFALL 100
#define MIN_RAINFALL 0

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
    int rainfall;
} Weather;

Weather generate_weather() {
    Weather weather;

    // Generate a random temperature between MIN_TEMPERATURE and MAX_TEMPERATURE
    weather.temperature = (rand() % (MAX_TEMPERATURE - MIN_TEMPERATURE + 1)) + MIN_TEMPERATURE;

    // Generate a random humidity between MIN_HUMIDITY and MAX_HUMIDITY
    weather.humidity = (rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1)) + MIN_HUMIDITY;

    // Generate a random wind speed between MIN_WIND_SPEED and MAX_WIND_SPEED
    weather.wind_speed = (rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1)) + MIN_WIND_SPEED;

    // Generate a random rainfall between MIN_RAINFALL and MAX_RAINFALL
    weather.rainfall = (rand() % (MAX_RAINFALL - MIN_RAINFALL + 1)) + MIN_RAINFALL;

    return weather;
}

void print_weather(Weather weather) {
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Wind speed: %d km/h\n", weather.wind_speed);
    printf("Rainfall: %d mm\n", weather.rainfall);
}

int main() {
    srand(time(NULL));

    Weather weather = generate_weather();

    print_weather(weather);

    return 0;
}