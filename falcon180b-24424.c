//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_YEAR 365
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60

struct Weather {
    int temperature;
    int humidity;
    int windSpeed;
    int precipitation;
};

void generateWeather(struct Weather *weather) {
    int temperature = rand() % 100;
    int humidity = rand() % 100;
    int windSpeed = rand() % 50 + 1;
    int precipitation = rand() % 100;

    weather->temperature = temperature;
    weather->humidity = humidity;
    weather->windSpeed = windSpeed;
    weather->precipitation = precipitation;
}

void printWeather(struct Weather weather) {
    printf("Temperature: %d\n", weather.temperature);
    printf("Humidity: %d\n", weather.humidity);
    printf("Wind Speed: %d\n", weather.windSpeed);
    printf("Precipitation: %d\n", weather.precipitation);
}

int main() {
    srand(time(NULL));

    int days = DAYS_IN_YEAR;
    int hours = HOURS_IN_DAY;
    int minutes = MINUTES_IN_HOUR;

    struct Weather weather;

    while (days > 0) {
        while (hours > 0) {
            while (minutes > 0) {
                generateWeather(&weather);
                printWeather(weather);

                minutes--;
            }

            hours--;
        }

        days--;
    }

    return 0;
}