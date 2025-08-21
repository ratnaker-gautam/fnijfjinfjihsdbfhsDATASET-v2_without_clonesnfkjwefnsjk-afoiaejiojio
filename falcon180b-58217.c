//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_WEATHER_TYPES 10

struct city {
    char name[50];
    int population;
    int temperature;
    int humidity;
};

struct weather_type {
    char name[50];
    int min_temperature;
    int max_temperature;
    int min_humidity;
    int max_humidity;
};

void generate_random_city(struct city* city) {
    city->population = rand() % 1000000;
    city->temperature = rand() % 100;
    city->humidity = rand() % 100;
}

void generate_random_weather_type(struct weather_type* weather_type) {
    weather_type->min_temperature = rand() % 100;
    weather_type->max_temperature = rand() % 100;
    weather_type->min_humidity = rand() % 100;
    weather_type->max_humidity = rand() % 100;
}

int main() {
    srand(time(NULL));

    struct city cities[MAX_CITIES];
    for (int i = 0; i < MAX_CITIES; i++) {
        generate_random_city(&cities[i]);
        printf("City %d: Name: %s, Population: %d, Temperature: %d, Humidity: %d\n",
               i + 1, cities[i].name, cities[i].population, cities[i].temperature, cities[i].humidity);
    }

    struct weather_type weather_types[MAX_WEATHER_TYPES];
    for (int i = 0; i < MAX_WEATHER_TYPES; i++) {
        generate_random_weather_type(&weather_types[i]);
        printf("Weather Type %d: Name: %s, Min Temperature: %d, Max Temperature: %d, Min Humidity: %d, Max Humidity: %d\n",
               i + 1, weather_types[i].name, weather_types[i].min_temperature, weather_types[i].max_temperature,
               weather_types[i].min_humidity, weather_types[i].max_humidity);
    }

    return 0;
}