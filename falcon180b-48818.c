//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MIN_TEMP -40
#define MAX_TEMP 40
#define MIN_HUMIDITY 0
#define MAX_HUMIDITY 100
#define MIN_WIND_SPEED 0
#define MAX_WIND_SPEED 30
#define MIN_PRESSURE 960
#define MAX_PRESSURE 1040
#define MIN_CLOUD_COVER 0
#define MAX_CLOUD_COVER 100
#define MIN_RAINFALL 0
#define MAX_RAINFALL 200

struct Weather {
    int temperature;
    int humidity;
    int windSpeed;
    int pressure;
    int cloudCover;
    int rainfall;
};

void generateWeather(struct Weather *weather) {
    srand(time(NULL));
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weather->windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weather->pressure = rand() % (MAX_PRESSURE - MIN_PRESSURE + 1) + MIN_PRESSURE;
    weather->cloudCover = rand() % (MAX_CLOUD_COVER - MIN_CLOUD_COVER + 1) + MIN_CLOUD_COVER;
    weather->rainfall = rand() % (MAX_RAINFALL - MIN_RAINFALL + 1) + MIN_RAINFALL;
}

void printWeather(struct Weather weather) {
    printf("Temperature: %d°C\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Wind Speed: %d km/h\n", weather.windSpeed);
    printf("Pressure: %d hPa\n", weather.pressure);
    printf("Cloud Cover: %d%%\n", weather.cloudCover);
    printf("Rainfall: %d mm\n", weather.rainfall);
}

int main() {
    struct Weather weather;

    generateWeather(&weather);
    printWeather(weather);

    return 0;
}