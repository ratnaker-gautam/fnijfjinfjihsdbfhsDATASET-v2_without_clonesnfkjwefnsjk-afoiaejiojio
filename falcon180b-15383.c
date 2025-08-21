//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define SECONDS_IN_MINUTE 60

#define SUNNY 1
#define CLOUDY 2
#define RAINY 3
#define STORMY 4

typedef struct {
    int temperature;
    int humidity;
    int windSpeed;
    int weatherType;
} Weather;

void generateWeather(Weather* weather) {
    weather->temperature = rand() % 41 + 10;
    weather->humidity = rand() % 101;
    weather->windSpeed = rand() % 21 + 5;

    switch (rand() % 4) {
        case 0:
            weather->weatherType = SUNNY;
            break;
        case 1:
            weather->weatherType = CLOUDY;
            break;
        case 2:
            weather->weatherType = RAINY;
            break;
        case 3:
            weather->weatherType = STORMY;
            break;
    }
}

void printWeather(Weather weather) {
    printf("The weather is %s with a temperature of %d degrees Celsius.\n",
           (weather.weatherType == SUNNY)? "sunny" :
           (weather.weatherType == CLOUDY)? "cloudy" :
           (weather.weatherType == RAINY)? "rainy" : "stormy",
           weather.temperature);
}

int main() {
    srand(time(NULL));

    Weather weather;
    generateWeather(&weather);

    int days = 0;

    while (days < DAYS_IN_WEEK) {
        printf("Day %d:\n", days + 1);

        for (int hour = 0; hour < HOURS_IN_DAY; hour++) {
            printf("Hour %d: ", hour + 1);

            for (int minute = 0; minute < MINUTES_IN_HOUR; minute++) {
                printf("%s ", (minute < 10)? "0" : "");
                printf("%d", minute + 1);

                if (minute % 5 == 0) {
                    printf("\n");
                }
            }

            if (hour % 3 == 0) {
                generateWeather(&weather);
            }

            printWeather(weather);

            if (hour % 6 == 0) {
                printf("\n");
            }
        }

        if (days % 1 == 0) {
            printf("\n");
        }

        days++;
    }

    return 0;
}