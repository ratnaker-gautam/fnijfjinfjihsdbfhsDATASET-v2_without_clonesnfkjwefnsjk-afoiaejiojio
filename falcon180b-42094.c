//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 365
#define MAX_HOURS 24
#define MAX_MINUTES 60
#define MAX_SECONDS 60
#define MAX_TEMP 100
#define MIN_TEMP 0

typedef struct {
    int day;
    int hour;
    int minute;
    int second;
    int temperature;
} WeatherData;

void initWeather(WeatherData* weather) {
    weather->day = 1;
    weather->hour = 0;
    weather->minute = 0;
    weather->second = 0;
    weather->temperature = 20;
}

void printWeather(WeatherData* weather) {
    printf("Day %d, Hour %d, Minute %d, Second %d, Temperature %d\n", weather->day, weather->hour, weather->minute, weather->second, weather->temperature);
}

void updateWeather(WeatherData* weather) {
    weather->second++;
    if (weather->second == MAX_SECONDS) {
        weather->second = 0;
        weather->minute++;
    }
    if (weather->minute == MAX_MINUTES) {
        weather->minute = 0;
        weather->hour++;
    }
    if (weather->hour == MAX_HOURS) {
        weather->hour = 0;
        weather->day++;
    }
    if (weather->day == MAX_DAYS) {
        weather->day = 1;
    }
    weather->temperature += rand() % 10 - 5;
    if (weather->temperature < MIN_TEMP) {
        weather->temperature = MIN_TEMP;
    }
    if (weather->temperature > MAX_TEMP) {
        weather->temperature = MAX_TEMP;
    }
}

int main() {
    srand(time(NULL));
    WeatherData weather;
    initWeather(&weather);
    while (1) {
        printWeather(&weather);
        updateWeather(&weather);
        sleep(1);
    }
    return 0;
}