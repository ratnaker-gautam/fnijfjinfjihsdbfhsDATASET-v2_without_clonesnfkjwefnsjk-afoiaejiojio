//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WEATHER_TYPES 6
#define DAYS_IN_WEEK 7
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60

typedef struct {
    int day;
    int hour;
    int minute;
    int temperature_celsius;
    int temperature_fahrenheit;
    char weather_type[20];
} weather_data_t;

weather_data_t weather_data[DAYS_IN_WEEK][HOURS_IN_DAY][MINUTES_IN_HOUR];

void init_weather_data(void);
void update_weather_data(void);
void print_weather_data(void);

int main(void) {
    srand(time(NULL));

    init_weather_data();

    while (1) {
        update_weather_data();
        print_weather_data();
        sleep(1); // simulate a day
    }

    return 0;
}

void init_weather_data(void) {
    int i, j, k;

    for (i = 0; i < DAYS_IN_WEEK; i++) {
        for (j = 0; j < HOURS_IN_DAY; j++) {
            for (k = 0; k < MINUTES_IN_HOUR; k++) {
                weather_data[i][j][k].temperature_celsius = rand() % 100 - 50;
                weather_data[i][j][k].temperature_fahrenheit = (weather_data[i][j][k].temperature_celsius * 9/5) + 32;
                strcpy(weather_data[i][j][k].weather_type, "sunny");
            }
        }
    }
}

void update_weather_data(void) {
    int i, j, k;

    for (i = 0; i < DAYS_IN_WEEK; i++) {
        for (j = 0; j < HOURS_IN_DAY; j++) {
            for (k = 0; k < MINUTES_IN_HOUR; k++) {
                if (rand() % 100 < 50) { // 50% chance of rain
                    strcpy(weather_data[i][j][k].weather_type, "rainy");
                } else {
                    strcpy(weather_data[i][j][k].weather_type, "sunny");
                }
            }
        }
    }
}

void print_weather_data(void) {
    int i, j, k;

    for (i = 0; i < DAYS_IN_WEEK; i++) {
        for (j = 0; j < HOURS_IN_DAY; j++) {
            for (k = 0; k < MINUTES_IN_HOUR; k++) {
                printf("%d:%d:%d - %d°C (%d°F), %s\n",
                       weather_data[i][j][k].day,
                       weather_data[i][j][k].hour,
                       weather_data[i][j][k].minute,
                       weather_data[i][j][k].temperature_celsius,
                       weather_data[i][j][k].temperature_fahrenheit,
                       weather_data[i][j][k].weather_type);
            }
        }
    }
}