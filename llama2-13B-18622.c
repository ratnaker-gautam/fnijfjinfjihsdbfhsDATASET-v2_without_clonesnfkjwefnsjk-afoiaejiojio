//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WEATHER_STATIONS 5
#define WEATHER_TYPES 4

struct weather_station {
    int id;
    char name[20];
    double temperature;
    double humidity;
    double wind_speed;
};

struct weather_type {
    char name[20];
    double probability;
};

void generate_weather(struct weather_station stations[WEATHER_STATIONS], struct weather_type types[WEATHER_TYPES]) {
    int i, j;
    for (i = 0; i < WEATHER_STATIONS; i++) {
        for (j = 0; j < WEATHER_TYPES; j++) {
            stations[i].temperature = (double)rand() / RAND_MAX * 10 - 5;
            stations[i].humidity = (double)rand() / RAND_MAX * 10 - 5;
            stations[i].wind_speed = (double)rand() / RAND_MAX * 10 - 5;
            stations[i].temperature += types[j].probability * (double)j;
        }
    }
}

void print_weather(struct weather_station stations[WEATHER_STATIONS]) {
    int i;
    for (i = 0; i < WEATHER_STATIONS; i++) {
        printf("Weather at station %d: Temperature: %f, Humidity: %f, Wind Speed: %f\n", i, stations[i].temperature, stations[i].humidity, stations[i].wind_speed);
    }
}

int main() {
    struct weather_station stations[WEATHER_STATIONS] = {
        {1, "Station 1", 0.0, 0.0, 0.0},
        {2, "Station 2", 0.0, 0.0, 0.0},
        {3, "Station 3", 0.0, 0.0, 0.0},
        {4, "Station 4", 0.0, 0.0, 0.0},
        {5, "Station 5", 0.0, 0.0, 0.0}
    };

    struct weather_type types[WEATHER_TYPES] = {
        {"Sunny", 0.6},
        {"Cloudy", 0.3},
        {"Rainy", 0.1},
        {"Thunderstorm", 0.05}
    };

    srand(time(NULL));

    generate_weather(stations, types);

    print_weather(stations);

    return 0;
}