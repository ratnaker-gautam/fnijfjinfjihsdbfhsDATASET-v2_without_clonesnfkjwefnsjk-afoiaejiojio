//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WEATHER_TYPES 5
#define DAYS_IN_MONTH 31

struct weather_data {
    char day[10];
    char weather[20];
    int temperature;
    int humidity;
};

struct weather_data weather_table[DAYS_IN_MONTH][WEATHER_TYPES];

void init_weather_table(void);
void print_weather(struct weather_data *weather);

int main(void) {
    srand(time(NULL));
    init_weather_table();

    for (int i = 0; i < DAYS_IN_MONTH; i++) {
        for (int j = 0; j < WEATHER_TYPES; j++) {
            struct weather_data *weather = &weather_table[i][j];
            weather->day[0] = '0' + i;
            weather->weather[0] = '0' + j;
            weather->temperature = (rand() % 100) - 50;
            weather->humidity = (rand() % 100) - 50;
        }
    }

    for (int i = 0; i < DAYS_IN_MONTH; i++) {
        for (int j = 0; j < WEATHER_TYPES; j++) {
            print_weather(&weather_table[i][j]);
        }
    }

    return 0;
}

void init_weather_table(void) {
    for (int i = 0; i < DAYS_IN_MONTH; i++) {
        for (int j = 0; j < WEATHER_TYPES; j++) {
            weather_table[i][j].day[0] = '0' + i;
            weather_table[i][j].weather[0] = '0' + j;
            weather_table[i][j].temperature = (rand() % 100) - 50;
            weather_table[i][j].humidity = (rand() % 100) - 50;
        }
    }
}

void print_weather(struct weather_data *weather) {
    printf("Day: %s\n", weather->day);
    printf("Weather: %s\n", weather->weather);
    printf("Temperature: %d\n", weather->temperature);
    printf("Humidity: %d\n", weather->humidity);
}