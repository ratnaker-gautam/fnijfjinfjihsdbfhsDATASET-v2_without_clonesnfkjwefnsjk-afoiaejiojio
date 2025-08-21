//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WEATHER_TYPES 5
#define MAX_DAYS 7

typedef struct {
    char day[3];
    char weather[5];
    int temperature;
    int humidity;
    int windSpeed;
} weather_data_t;

weather_data_t weather_data[MAX_DAYS][MAX_WEATHER_TYPES];
int current_day = 0;
int current_weather = 0;

void init_weather() {
    int i, j;

    for (i = 0; i < MAX_DAYS; i++) {
        for (j = 0; j < MAX_WEATHER_TYPES; j++) {
            weather_data[i][j].day[0] = 'M';
            weather_data[i][j].day[1] = 'o';
            weather_data[i][j].day[2] = 'n';
            weather_data[i][j].weather[0] = 'C';
            weather_data[i][j].weather[1] = 'l';
            weather_data[i][j].weather[2] = 'o';
            weather_data[i][j].weather[3] = 'u';
            weather_data[i][j].weather[4] = 'd';
            weather_data[i][j].temperature = (int)(rand() % 20) + 20;
            weather_data[i][j].humidity = (int)(rand() % 100);
            weather_data[i][j].windSpeed = (int)(rand() % 20);
        }
    }
}

void print_weather() {
    int i, j;

    for (i = 0; i < MAX_DAYS; i++) {
        for (j = 0; j < MAX_WEATHER_TYPES; j++) {
            printf("%c%c%c - %s - %d°C - %d%% - %d km/h\n",
                   weather_data[i][j].day,
                   weather_data[i][j].weather,
                   weather_data[i][j].temperature,
                   weather_data[i][j].humidity,
                   weather_data[i][j].windSpeed);
        }
    }
}

int main() {
    srand(time(NULL));
    init_weather();

    for (int i = 0; i < MAX_DAYS; i++) {
        current_day = i;
        current_weather = rand() % MAX_WEATHER_TYPES;
        print_weather();
        sleep(rand() % 1000);
    }

    return 0;
}