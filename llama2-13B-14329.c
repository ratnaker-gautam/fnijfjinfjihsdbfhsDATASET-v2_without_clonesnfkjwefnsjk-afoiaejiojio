//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WEATHER_STATIONS 5
#define WEATHER_TYPES 5

typedef struct weather_station {
    char name[50];
    float temp;
    float hum;
    float pressure;
    float wind_speed;
} weather_station_t;

typedef struct weather_data {
    weather_station_t stations[WEATHER_STATIONS];
    int current_station;
} weather_data_t;

void init_weather_data(weather_data_t *data);
void update_weather_data(weather_data_t *data);
void print_weather_data(weather_data_t *data);

int main() {
    weather_data_t data;
    init_weather_data(&data);

    for (int i = 0; i < 100; i++) {
        update_weather_data(&data);
        print_weather_data(&data);
    }

    return 0;
}

void init_weather_data(weather_data_t *data) {
    for (int i = 0; i < WEATHER_STATIONS; i++) {
        strcpy(data->stations[i].name, "Weather Station ");
        data->stations[i].temp = (float)rand() / RAND_MAX * 10 - 5;
        data->stations[i].hum = (float)rand() / RAND_MAX * 10 - 5;
        data->stations[i].pressure = (float)rand() / RAND_MAX * 1000 - 500;
        data->stations[i].wind_speed = (float)rand() / RAND_MAX * 10 - 5;
    }
    data->current_station = 0;
}

void update_weather_data(weather_data_t *data) {
    for (int i = 0; i < WEATHER_STATIONS; i++) {
        if (data->current_station == i) {
            data->stations[i].temp += (float)rand() / RAND_MAX * 0.1;
            data->stations[i].hum += (float)rand() / RAND_MAX * 0.1;
            data->stations[i].pressure += (float)rand() / RAND_MAX * 0.1;
            data->stations[i].wind_speed += (float)rand() / RAND_MAX * 0.1;
        }
    }
}

void print_weather_data(weather_data_t *data) {
    for (int i = 0; i < WEATHER_STATIONS; i++) {
        printf("%s: %f, %f, %f, %f\n", data->stations[i].name, data->stations[i].temp, data->stations[i].hum, data->stations[i].pressure, data->stations[i].wind_speed);
    }
}