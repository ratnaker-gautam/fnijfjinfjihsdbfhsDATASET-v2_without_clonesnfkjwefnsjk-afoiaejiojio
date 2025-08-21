//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 4
#define WEATHER_TYPES_STRINGS {"Sunny", "Cloudy", "Rainy", "Stormy"}
#define MIN_TEMP -10
#define MAX_TEMP 40
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 50
#define MIN_AIR_PRESSURE 950
#define MAX_AIR_PRESSURE 1050

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int airPressure;
    char weatherType[20];
} Weather;

void generateRandomWeather(Weather *weather) {
    srand(time(NULL));
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weather->windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weather->airPressure = rand() % (MAX_AIR_PRESSURE - MIN_AIR_PRESSURE + 1) + MIN_AIR_PRESSURE;
    weather->weatherType[0] = '\0';
    switch (rand() % WEATHER_TYPES) {
        case 0:
            strcpy(weather->weatherType, "Sunny");
            break;
        case 1:
            strcpy(weather->weatherType, "Cloudy");
            break;
        case 2:
            strcpy(weather->weatherType, "Rainy");
            break;
        case 3:
            strcpy(weather->weatherType, "Stormy");
            break;
    }
}

void printWeather(Weather weather) {
    printf("The current weather is %s with a temperature of %d degrees Celsius, humidity of %d%, wind speed of %d m/s, and air pressure of %d hPa.\n", weather.weatherType, weather.temperature, weather.humidity, weather.windSpeed, weather.airPressure);
}

int main() {
    Weather currentWeather;
    generateRandomWeather(&currentWeather);
    printWeather(currentWeather);
    return 0;
}