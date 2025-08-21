//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WEATHER_CHANNELS 5
#define WEATHER_TYPES 5

typedef struct weather_data {
    int temperature;
    int humidity;
    int wind_speed;
    char weather_type[10];
} weather_data_t;

weather_data_t weather[WEATHER_CHANNELS][WEATHER_TYPES];

void init_weather(void);
void update_weather(void);
void print_weather(void);

int main(void) {
    srand(time(NULL));

    init_weather();

    while (1) {
        update_weather();
        print_weather();
    }

    return 0;
}

void init_weather(void) {
    int i, j;

    for (i = 0; i < WEATHER_CHANNELS; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            weather[i][j].temperature = rand() % 100 + 20;
            weather[i][j].humidity = rand() % 100 + 50;
            weather[i][j].wind_speed = rand() % 10 + 5;
            strcpy(weather[i][j].weather_type, "Sunny");
        }
    }
}

void update_weather(void) {
    int i, j;

    for (i = 0; i < WEATHER_CHANNELS; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            if (rand() % 100 < 50) {
                weather[i][j].temperature += (rand() % 10 - 5);
            } else {
                weather[i][j].temperature -= (rand() % 10 - 5);
            }
            if (rand() % 100 < 50) {
                weather[i][j].humidity += (rand() % 10 - 5);
            } else {
                weather[i][j].humidity -= (rand() % 10 - 5);
            }
            if (rand() % 100 < 50) {
                weather[i][j].wind_speed += (rand() % 10 - 5);
            } else {
                weather[i][j].wind_speed -= (rand() % 10 - 5);
            }
            if (rand() % 100 < 50) {
                strcpy(weather[i][j].weather_type, "Rainy");
            } else {
                strcpy(weather[i][j].weather_type, "Sunny");
            }
        }
    }
}

void print_weather(void) {
    int i, j;

    for (i = 0; i < WEATHER_CHANNELS; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            printf("%d/%d %s\n", weather[i][j].temperature, weather[i][j].humidity, weather[i][j].weather_type);
        }
    }
}