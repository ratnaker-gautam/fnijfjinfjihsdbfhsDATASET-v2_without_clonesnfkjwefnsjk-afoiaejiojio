//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_TYPES (3)
#define DAY_LENGTH (24)

struct weather {
    char type[20];
    int temp;
    int humidity;
    int wind_speed;
};

struct weather weather_array[WEATHER_TYPES][DAY_LENGTH];
int current_weather = 0;

void init_weather() {
    int i, j;

    for (i = 0; i < WEATHER_TYPES; i++) {
        for (j = 0; j < DAY_LENGTH; j++) {
            weather_array[i][j].type[0] = '\0';
            weather_array[i][j].temp = rand() % 100 - 50;
            weather_array[i][j].humidity = rand() % 100 - 50;
            weather_array[i][j].wind_speed = rand() % 10 - 5;
        }
    }
}

void update_weather() {
    int i, j;

    for (i = 0; i < WEATHER_TYPES; i++) {
        for (j = 0; j < DAY_LENGTH; j++) {
            if (weather_array[i][j].type[0] == 'S') {
                weather_array[i][j].temp += (rand() % 10 - 5) * 2;
            } else if (weather_array[i][j].type[0] == 'R') {
                weather_array[i][j].humidity += (rand() % 10 - 5) * 2;
            } else if (weather_array[i][j].type[0] == 'W') {
                weather_array[i][j].wind_speed += (rand() % 10 - 5) * 2;
            }
        }
    }
}

void print_weather() {
    int i, j;

    for (i = 0; i < WEATHER_TYPES; i++) {
        for (j = 0; j < DAY_LENGTH; j++) {
            printf("%c: %d°C, %d%% humidity, %d km/h wind\n",
                   weather_array[i][j].type,
                   weather_array[i][j].temp,
                   weather_array[i][j].humidity,
                   weather_array[i][j].wind_speed);
        }
    }
}

int main() {
    srand(time(NULL));
    init_weather();

    for (int i = 0; i < 365; i++) {
        update_weather();
        print_weather();
    }

    return 0;
}