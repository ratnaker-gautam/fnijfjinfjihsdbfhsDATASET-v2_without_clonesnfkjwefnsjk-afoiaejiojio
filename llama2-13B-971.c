//LLAMA2-13B DATASET v1.0 Category: Weather simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_WEATHER_TYPES 10
#define MAX_CITIES 10

typedef struct {
    char *name;
    int temperature;
    int humidity;
    int windSpeed;
} weather_data_t;

typedef struct {
    char *name;
    weather_data_t weather;
} city_data_t;

city_data_t cities[MAX_CITIES] = {
    {"New York", {.temperature = 22, .humidity = 60, .windSpeed = 15}},
    {"Los Angeles", {.temperature = 28, .humidity = 40, .windSpeed = 10}},
    {"Chicago", {.temperature = 20, .humidity = 70, .windSpeed = 20}},
    {"Houston", {.temperature = 25, .humidity = 80, .windSpeed = 15}},
    {"Phoenix", {.temperature = 35, .humidity = 40, .windSpeed = 10}},
    {"Philadelphia", {.temperature = 22, .humidity = 60, .windSpeed = 15}},
    {"San Antonio", {.temperature = 26, .humidity = 70, .windSpeed = 20}},
    {"San Diego", {.temperature = 24, .humidity = 60, .windSpeed = 10}},
    {"Dallas", {.temperature = 23, .humidity = 70, .windSpeed = 20}},
    {"San Jose", {.temperature = 25, .humidity = 60, .windSpeed = 15}}
};

void print_weather(city_data_t *city) {
    printf("Weather in %s: %s\n", city->name, city->weather.temperature == 25 ? "sunny" : "rainy");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_CITIES; i++) {
        city_data_t *city = &cities[i];
        city->weather.temperature = (rand() % 10) - 5;
        city->weather.humidity = (rand() % 10) - 5;
        city->weather.windSpeed = (rand() % 10) - 5;

        print_weather(city);
    }

    return 0;
}