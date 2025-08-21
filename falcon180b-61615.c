//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP 50
#define MIN_TEMP -50
#define MAX_HUMIDITY 100
#define MIN_HUMIDITY 0
#define MAX_WIND_SPEED 50
#define MIN_WIND_SPEED 0
#define MAX_CLOUDINESS 100
#define MIN_CLOUDINESS 0
#define MAX_RAINFALL 100
#define MIN_RAINFALL 0
#define MAX_SUNSHINE 100
#define MIN_SUNSHINE 0
#define MAX_PRESSURE 1200
#define MIN_PRESSURE 700
#define MAX_VISIBILITY 10000
#define MIN_VISIBILITY 100

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int cloudiness;
    int rainfall;
    int sunshine;
    int pressure;
    int visibility;
} Weather;

void initWeather(Weather* weather) {
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->humidity = rand() % (MAX_HUMIDITY - MIN_HUMIDITY + 1) + MIN_HUMIDITY;
    weather->windSpeed = rand() % (MAX_WIND_SPEED - MIN_WIND_SPEED + 1) + MIN_WIND_SPEED;
    weather->cloudiness = rand() % (MAX_CLOUDINESS - MIN_CLOUDINESS + 1) + MIN_CLOUDINESS;
    weather->rainfall = rand() % (MAX_RAINFALL - MIN_RAINFALL + 1) + MIN_RAINFALL;
    weather->sunshine = rand() % (MAX_SUNSHINE - MIN_SUNSHINE + 1) + MIN_SUNSHINE;
    weather->pressure = rand() % (MAX_PRESSURE - MIN_PRESSURE + 1) + MIN_PRESSURE;
    weather->visibility = rand() % (MAX_VISIBILITY - MIN_VISIBILITY + 1) + MIN_VISIBILITY;
}

void printWeather(const Weather* weather) {
    printf("Temperature: %d°C\n", weather->temperature);
    printf("Humidity: %d%%\n", weather->humidity);
    printf("Wind Speed: %d m/s\n", weather->windSpeed);
    printf("Cloudiness: %d%%\n", weather->cloudiness);
    printf("Rainfall: %d mm\n", weather->rainfall);
    printf("Sunshine: %d hours\n", weather->sunshine);
    printf("Pressure: %d hPa\n", weather->pressure);
    printf("Visibility: %d meters\n", weather->visibility);
}

int main() {
    srand(time(NULL));

    Weather currentWeather;
    initWeather(&currentWeather);

    printf("Current weather:\n");
    printWeather(&currentWeather);

    return 0;
}