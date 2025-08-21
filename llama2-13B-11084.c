//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WEATHER_TYPES 5
#define DAY_LENGTH 24

typedef struct {
    int temperature;
    int humidity;
    int wind_speed;
    char weather_type[20];
} weather_data_t;

weather_data_t weather[5];

void init_weather() {
    int i;

    for (i = 0; i < 5; i++) {
        weather[i].temperature = (rand() % 40) + 20;
        weather[i].humidity = (rand() % 60) + 20;
        weather[i].wind_speed = (rand() % 10) + 5;
        strcpy(weather[i].weather_type, "Clear");
    }
}

void update_weather() {
    int i, j;

    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            if (weather[i].temperature > weather[j].temperature) {
                weather[i].temperature = weather[j].temperature;
                weather[i].humidity = weather[j].humidity;
                weather[i].wind_speed = weather[j].wind_speed;
                strcpy(weather[i].weather_type, weather[j].weather_type);
            }
        }
    }
}

void print_weather() {
    int i;

    for (i = 0; i < 5; i++) {
        printf("%d %d %d %s\n", weather[i].temperature, weather[i].humidity, weather[i].wind_speed, weather[i].weather_type);
    }
}

int main() {
    srand(time(NULL));

    init_weather();

    for (int i = 0; i < DAY_LENGTH; i++) {
        update_weather();
        print_weather();
    }

    return 0;
}