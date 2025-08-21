//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: energetic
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

void printWeather(Weather weather) {
    printf("Temperature: %d\n", weather.temperature);
    printf("Humidity: %d\n", weather.humidity);
    printf("Wind Speed: %d\n", weather.windSpeed);
}

int main() {
    srand(time(NULL));

    int year = 0;
    Weather weather;

    while (1) {
        year++;

        for (int day = 1; day <= DAYS_IN_YEAR; day++) {
            int hour = 0;

            while (hour < HOURS_IN_DAY) {
                int minute = 0;

                while (minute < MINUTES_IN_HOUR) {
                    int second = 0;

                    while (second < SECONDS_IN_MINUTE) {
                        weather.temperature = rand() % 100;
                        weather.humidity = rand() % 100;
                        weather.windSpeed = rand() % 100;

                        printf("Day %d, Hour %d, Minute %d, Second %d: ", day, hour, minute, second);
                        printWeather(weather);

                        second++;
                    }

                    minute++;
                }

                hour++;
            }
        }
    }

    return 0;
}