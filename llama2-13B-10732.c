//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define DAYS_IN_MONTH 30

typedef struct {
    int day;
    int month;
    int temperature;
    int humidity;
    int weather;
} weather_data_t;

weather_data_t weather_data[DAYS_IN_MONTH][WEATHER_TYPES];

void init_weather_data(void);
void generate_weather_data(void);
void print_weather_data(void);

int main(void) {
    init_weather_data();
    generate_weather_data();
    print_weather_data();
    return 0;
}

void init_weather_data(void) {
    int i, j;

    for (i = 0; i < DAYS_IN_MONTH; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            weather_data[i][j].day = i;
            weather_data[i][j].month = i / 10;
            weather_data[i][j].temperature = (rand() % 100) + 20;
            weather_data[i][j].humidity = (rand() % 100) + 50;
            weather_data[i][j].weather = j % 2 == 0 ? WEATHER_TYPES : WEATHER_TYPES + 1;
        }
    }
}

void generate_weather_data(void) {
    int i, j;

    for (i = 0; i < DAYS_IN_MONTH; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            if (weather_data[i][j].weather == WEATHER_TYPES) {
                weather_data[i][j].temperature += (rand() % 10) - 5;
                weather_data[i][j].humidity += (rand() % 10) - 5;
            }
        }
    }
}

void print_weather_data(void) {
    int i, j;

    for (i = 0; i < DAYS_IN_MONTH; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            printf("%d-%d-%d: %d°C, %d%%\n",
                   weather_data[i][j].day,
                   weather_data[i][j].month,
                   weather_data[i][j].temperature,
                   weather_data[i][j].humidity);
        }
    }
}