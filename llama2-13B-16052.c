//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TEMP 30
#define MIN_TEMP 0
#define MAX_HUM 100
#define MIN_HUM 0
#define WIND_SPEED 10

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} weather_t;

weather_t current_weather;
weather_t forecast[3];

void init_weather(void) {
    current_weather.temperature = (rand() % (MAX_TEMP - MIN_TEMP + 1)) + MIN_TEMP;
    current_weather.humidity = (rand() % (MAX_HUM - MIN_HUM + 1)) + MIN_HUM;
    current_weather.windSpeed = (rand() % (WIND_SPEED - 1)) + 1;

    forecast[0].temperature = current_weather.temperature;
    forecast[0].humidity = current_weather.humidity;
    forecast[0].windSpeed = current_weather.windSpeed;

    for (int i = 1; i < 3; i++) {
        forecast[i].temperature = (current_weather.temperature + (rand() % 10 - 5)) / 2;
        forecast[i].humidity = (current_weather.humidity + (rand() % 10 - 5)) / 2;
        forecast[i].windSpeed = (current_weather.windSpeed + (rand() % 10 - 5)) / 2;
    }
}

void print_weather(void) {
    printf("Current Weather Conditions for Climateville:\n");
    printf("Temperature: %d degrees Celsius\n", current_weather.temperature);
    printf("Humidity: %d percent\n", current_weather.humidity);
    printf("Wind Speed: %d kilometers per hour\n", current_weather.windSpeed);

    printf("Forecast for the next 3 days:\n");
    for (int i = 0; i < 3; i++) {
        printf("Day %d: Temperature: %d degrees Celsius, Humidity: %d percent, Wind Speed: %d kilometers per hour\n",
               i + 1, forecast[i].temperature, forecast[i].humidity, forecast[i].windSpeed);
    }
}

int main(void) {
    srand(time(NULL));
    init_weather();

    while (1) {
        print_weather();
        sleep(60);
    }

    return 0;
}