//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WEATHER_TYPES 4
#define DAY_LENGTH 24

typedef struct {
    char type[20];
    int temp;
    int humidity;
} weather_data_t;

weather_data_t weather_data[WEATHER_TYPES][DAY_LENGTH];

void init_weather(void);
void update_weather(void);
void print_weather(void);

int main(void) {
    init_weather();

    while (1) {
        update_weather();
        print_weather();
        sleep(60);
    }

    return 0;
}

void init_weather(void) {
    int i, j;

    for (i = 0; i < WEATHER_TYPES; i++) {
        for (j = 0; j < DAY_LENGTH; j++) {
            weather_data[i][j].type[0] = '\0';
            weather_data[i][j].temp = (rand() % 100) - 50;
            weather_data[i][j].humidity = (rand() % 100) - 50;
        }
    }
}

void update_weather(void) {
    int i, j;

    for (i = 0; i < WEATHER_TYPES; i++) {
        for (j = 0; j < DAY_LENGTH; j++) {
            if (rand() % 100 < 50) {
                weather_data[i][j].temp += (rand() % 10) - 5;
            } else {
                weather_data[i][j].humidity += (rand() % 10) - 5;
            }
        }
    }
}

void print_weather(void) {
    int i, j;

    for (i = 0; i < WEATHER_TYPES; i++) {
        for (j = 0; j < DAY_LENGTH; j++) {
            printf("%s %d°C, %d%%\n", weather_data[i][j].type, weather_data[i][j].temp, weather_data[i][j].humidity);
        }
    }
}