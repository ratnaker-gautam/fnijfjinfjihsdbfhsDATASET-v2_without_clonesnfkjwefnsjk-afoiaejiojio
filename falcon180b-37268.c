//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60
#define MIN_TEMP -50
#define MAX_TEMP 50
#define HIGH_HUMIDITY 90
#define LOW_HUMIDITY 10
#define SUNNY 0
#define CLOUDY 1
#define RAINY 2
#define SNOWY 3

typedef struct {
    int day;
    int hour;
    int minute;
    int second;
    int temperature;
    int humidity;
    int weather;
} Weather;

void generateWeather(Weather* weather) {
    srand(time(NULL));
    weather->day = rand() % MAX_DAYS;
    weather->hour = rand() % MAX_HOURS;
    weather->minute = rand() % MAX_MINUTES;
    weather->second = rand() % MAX_SECONDS;
    weather->temperature = rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP;
    weather->humidity = rand() % HIGH_HUMIDITY + LOW_HUMIDITY;
    weather->weather = rand() % 4;
}

void printWeather(Weather weather) {
    printf("Day: %d\n", weather.day);
    printf("Hour: %d\n", weather.hour);
    printf("Minute: %d\n", weather.minute);
    printf("Second: %d\n", weather.second);
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Weather: ");
    switch(weather.weather) {
        case SUNNY:
            printf("Sunny\n");
            break;
        case CLOUDY:
            printf("Cloudy\n");
            break;
        case RAINY:
            printf("Rainy\n");
            break;
        case SNOWY:
            printf("Snowy\n");
            break;
        default:
            printf("Unknown\n");
            break;
    }
}

int main() {
    Weather weather;
    generateWeather(&weather);
    printWeather(weather);
    return 0;
}