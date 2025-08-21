//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WEATHER_TYPES 10
#define HOURS_IN_DAY 24
#define DAYS_IN_YEAR 365

struct weather {
    int type;
    int hour;
    float temperature;
    float humidity;
    float windSpeed;
};

struct day {
    int dayOfYear;
    struct weather weather[HOURS_IN_DAY];
};

struct year {
    int year;
    struct day days[DAYS_IN_YEAR];
};

void initWeather(struct year *year) {
    int i, j;

    for (i = 0; i < DAYS_IN_YEAR; i++) {
        for (j = 0; j < HOURS_IN_DAY; j++) {
            struct weather *weather = &year->days[i].weather[j];

            weather->type = random() % WEATHER_TYPES;
            weather->hour = j;

            switch (weather->type) {
                case 0: // Sunny
                    weather->temperature = (float)random() / RAND_MAX * 25.0f + 20.0f;
                    weather->humidity = 0.5f;
                    weather->windSpeed = 0.5f;
                    break;
                case 1: // Cloudy
                    weather->temperature = (float)random() / RAND_MAX * 20.0f + 15.0f;
                    weather->humidity = 0.8f;
                    weather->windSpeed = 1.0f;
                    break;
                case 2: // Rainy
                    weather->temperature = (float)random() / RAND_MAX * 15.0f + 10.0f;
                    weather->humidity = 0.9f;
                    weather->windSpeed = 1.5f;
                    break;
                default:
                    weather->temperature = (float)random() / RAND_MAX * 25.0f + 20.0f;
                    weather->humidity = 0.5f;
                    weather->windSpeed = 0.5f;
                    break;
            }
        }
    }
}

void printWeather(struct year *year) {
    int i, j;

    for (i = 0; i < DAYS_IN_YEAR; i++) {
        for (j = 0; j < HOURS_IN_DAY; j++) {
            struct weather *weather = &year->days[i].weather[j];

            printf("%d:%02d %c%s %5.1f°C %5.1f%% %3.1f km/h\n",
                   i, j, weather->type == 0 ? 'S' : weather->type == 1 ? 'C' : 'R',
                   weather->type == 0 ? "Sunny" : weather->type == 1 ? "Cloudy" : "Rainy",
                   weather->temperature, weather->humidity, weather->windSpeed);
        }
    }
}

int main() {
    struct year year;

    initWeather(&year);

    printWeather(&year);

    return 0;
}