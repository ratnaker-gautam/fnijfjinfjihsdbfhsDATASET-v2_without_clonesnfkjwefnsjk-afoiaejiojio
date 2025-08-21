//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define WEATHER_COUNT 5

typedef struct {
    int day;
    int temperature[WEATHER_COUNT];
} WeatherDay;

void generate_weather(WeatherDay *day, int prev_day_temp_avg);

int main() {
    srand(time(NULL));
    WeatherDay weather[MAX_DAYS];

    weather[0].day = 0;
    generate_weather(&weather[0], 20); // initialize first day temperature with a given value

    for (int i = 1; i < MAX_DAYS; i++) {
        weather[i].day = i;
        generate_weather(&weather[i], weather[i - 1].temperature[rand() % WEATHER_COUNT]);
    }

    printf("Weather simulation results:\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("Day %d: ", weather[i].day);
        for (int j = 0; j < WEATHER_COUNT; j++) {
            printf(" %d°C", weather[i].temperature[j]);
        }
        printf("\n");
    }

    return 0;
}

void generate_weather(WeatherDay *day, int prev_day_temp_avg) {
    for (int i = 0; i < WEATHER_COUNT; i++) {
        day->temperature[i] = prev_day_temp_avg + rand() % 5 - rand() % 5; // generate random temperature within +- 5°C of average
    }

    if (day->day > 0) {
        int sum = 0;
        for (int i = 0; i < WEATHER_COUNT; i++) {
            sum += day->temperature[i];
        }
        int new_avg = sum / WEATHER_COUNT;
        generate_weather(day, new_avg);
    }
}