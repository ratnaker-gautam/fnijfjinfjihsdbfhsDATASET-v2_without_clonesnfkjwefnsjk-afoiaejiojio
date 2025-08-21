//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WEATHER_TYPES 6
#define DAYS_IN_WEEK 7

typedef struct weather_data {
    char day_name[3];
    char weather_type[3];
    int temperature;
    int humidity;
} weather_data_t;

weather_data_t weather_data[DAYS_IN_WEEK][WEATHER_TYPES];

void init_weather_data(void);
void print_weather_forecast(void);
void update_weather_data(int day, int type);

int main(void) {
    srand(time(NULL));
    init_weather_data();

    while (1) {
        print_weather_forecast();
        sleep(3);
    }

    return 0;
}

void init_weather_data(void) {
    int i, j;

    for (i = 0; i < DAYS_IN_WEEK; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            weather_data[i][j].day_name[0] = 'M';
            weather_data[i][j].day_name[1] = 'o';
            weather_data[i][j].day_name[2] = 'n';
            weather_data[i][j].weather_type[0] = 'S';
            weather_data[i][j].weather_type[1] = 'u';
            weather_data[i][j].weather_type[2] = 'n';
            weather_data[i][j].temperature = (rand() % 20) - 10;
            weather_data[i][j].humidity = (rand() % 100) + 10;
        }
    }
}

void print_weather_forecast(void) {
    int i, j;

    for (i = 0; i < DAYS_IN_WEEK; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            printf("%c %c %d%c %d%c\n",
                   weather_data[i][j].day_name,
                   weather_data[i][j].weather_type,
                   weather_data[i][j].temperature,
                   weather_data[i][j].humidity);
        }
    }
}

void update_weather_data(int day, int type) {
    int i, j;

    for (i = 0; i < DAYS_IN_WEEK; i++) {
        if (i == day) {
            for (j = 0; j < WEATHER_TYPES; j++) {
                if (weather_data[i][j].weather_type[0] == 'S' &&
                    weather_data[i][j].weather_type[1] == 'u' &&
                    weather_data[i][j].weather_type[2] == 'n') {
                    weather_data[i][j].weather_type[0] = 'R';
                    weather_data[i][j].weather_type[1] = 'a';
                    weather_data[i][j].weather_type[2] = 'i';
                } else if (weather_data[i][j].weather_type[0] == 'R' &&
                           weather_data[i][j].weather_type[1] == 'a' &&
                           weather_data[i][j].weather_type[2] == 'i') {
                    weather_data[i][j].weather_type[0] = 'S';
                    weather_data[i][j].weather_type[1] = 'u';
                    weather_data[i][j].weather_type[2] = 'n';
                }
            }
        }
    }
}