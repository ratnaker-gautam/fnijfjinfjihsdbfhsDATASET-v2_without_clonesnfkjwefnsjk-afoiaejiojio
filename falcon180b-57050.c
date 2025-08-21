//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DAYS 30
#define MAX_TEMP 100
#define MIN_TEMP 0
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP)
#define TEMP_STEP (TEMP_RANGE / (MAX_DAYS - 1))

enum {
    CLEAR,
    CLOUDY,
    RAINY,
    SNOWY
};

struct day {
    int temperature;
    enum { WEATHER_TYPE } weather;
};

void generate_weather(struct day *day, int day_num) {
    if (day_num > MAX_DAYS - 1) {
        return;
    }

    int temp = MIN_TEMP + day_num * TEMP_STEP;
    enum { WEATHER_TYPE } weather = CLEAR;

    if (temp > (MAX_TEMP - 5)) {
        weather = RAINY;
    } else if (temp > (MAX_TEMP - 10)) {
        weather = CLOUDY;
    } else if (temp < (MIN_TEMP + 5)) {
        weather = SNOWY;
    }

    day->temperature = temp;
    day->weather = weather;

    generate_weather(day + 1, day_num + 1);
}

int main() {
    struct day weather_data[MAX_DAYS];

    srand(time(NULL));

    generate_weather(weather_data, 0);

    printf("30-day weather forecast:\n");
    for (int i = 0; i < MAX_DAYS; i++) {
        printf("%d: %d %s\n", i + 1, weather_data[i].temperature,
               (weather_data[i].weather == CLEAR)? "Clear" :
               (weather_data[i].weather == CLOUDY)? "Cloudy" :
               (weather_data[i].weather == RAINY)? "Rainy" :
               (weather_data[i].weather == SNOWY)? "Snowy" : "Unknown");
    }

    return 0;
}