//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 4
#define MIN_TEMP -10
#define MAX_TEMP 40
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 20
#define MIN_RAIN_AMOUNT 0
#define MAX_RAIN_AMOUNT 100

enum {
    SUNNY,
    CLOUDY,
    RAINY,
    SNOWY
};

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int rainAmount;
    char weatherType;
} Weather;

void generateRandomWeather(Weather* weather) {
    srand(time(NULL));
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weather->windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weather->rainAmount = rand() % (MAX_RAIN_AMOUNT - MIN_RAIN_AMOUNT + 1) + MIN_RAIN_AMOUNT;
    weather->weatherType = rand() % WEATHER_TYPES;
}

void printWeather(Weather weather) {
    switch (weather.weatherType) {
        case SUNNY:
            printf("It's a sunny day with %d degrees Celsius, %d%% humidity, %d m/s wind speed, and %d mm of rain.\n", weather.temperature, weather.humidity, weather.windSpeed, weather.rainAmount);
            break;
        case CLOUDY:
            printf("It's a cloudy day with %d degrees Celsius, %d%% humidity, %d m/s wind speed, and %d mm of rain.\n", weather.temperature, weather.humidity, weather.windSpeed, weather.rainAmount);
            break;
        case RAINY:
            printf("It's a rainy day with %d degrees Celsius, %d%% humidity, %d m/s wind speed, and %d mm of rain.\n", weather.temperature, weather.humidity, weather.windSpeed, weather.rainAmount);
            break;
        case SNOWY:
            printf("It's a snowy day with %d degrees Celsius, %d%% humidity, %d m/s wind speed, and %d mm of rain.\n", weather.temperature, weather.humidity, weather.windSpeed, weather.rainAmount);
            break;
    }
}

int main() {
    Weather weather;
    int i;

    for (i = 0; i < 100; i++) {
        generateRandomWeather(&weather);
        printWeather(weather);
    }

    return 0;
}