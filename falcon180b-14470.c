//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_YEAR 365
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
} Weather;

void generateWeather(Weather *weather) {
    weather->temperature = rand() % 40 + 1;
    weather->humidity = rand() % 101;
    weather->windSpeed = rand() % 21 + 1;
}

void printWeather(Weather weather) {
    printf("Temperature: %d degrees Celsius\n", weather.temperature);
    printf("Humidity: %d%%\n", weather.humidity);
    printf("Wind Speed: %d km/h\n", weather.windSpeed);
}

int main() {
    srand(time(NULL));

    Weather currentWeather;
    generateWeather(&currentWeather);

    printf("Current weather:\n");
    printWeather(currentWeather);

    for (int i = 0; i < DAYS_IN_YEAR; i++) {
        Weather tomorrowsWeather;
        generateWeather(&tomorrowsWeather);

        printf("\nTomorrow's weather:\n");
        printWeather(tomorrowsWeather);

        printf("\nIn %d days, the weather will be:\n", i + 1);
        for (int j = 0; j < HOURS_IN_DAY; j++) {
            Weather hourlyWeather;
            generateWeather(&hourlyWeather);

            printf("Hour %d: ", j + 1);
            printWeather(hourlyWeather);
        }

        printf("\n");
    }

    return 0;
}