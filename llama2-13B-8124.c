//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES 5
#define DAYS 7

typedef struct weather_data {
    char day[5];
    char weather_type[5];
    int temperature;
    int humidity;
} weather_data_t;

weather_data_t weather[DAYS][WEATHER_TYPES];

void init_weather(void);
void print_weather(void);

int main(void) {
    srand(time(NULL));
    init_weather();

    for (int i = 0; i < DAYS; i++) {
        for (int j = 0; j < WEATHER_TYPES; j++) {
            weather[i][j].temperature = rand() % 20 - 10;
            weather[i][j].humidity = rand() % 100;
        }
    }

    print_weather();

    return 0;
}

void init_weather(void) {
    for (int i = 0; i < DAYS; i++) {
        for (int j = 0; j < WEATHER_TYPES; j++) {
            weather[i][j].day[0] = 'M';
            weather[i][j].weather_type[0] = 'S';
        }
    }
}

void print_weather(void) {
    for (int i = 0; i < DAYS; i++) {
        for (int j = 0; j < WEATHER_TYPES; j++) {
            printf("%c %s %d%% %d\n", weather[i][j].day, weather[i][j].weather_type, weather[i][j].humidity, weather[i][j].temperature);
        }
    }
}