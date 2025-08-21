//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define WEATHER_SIZE 10
#define CITIES_SIZE 5

typedef struct {
    char name[20];
    int id;
    float temperature;
    char weather[10];
} City;

City cities[CITIES_SIZE] = {
    {"London", 1, 12.5, "Rainy"},
    {"Paris", 2, 15.2, "Sunny"},
    {"Rome", 3, 20.3, "Cloudy"},
    {"Berlin", 4, 10.1, "Snowy"},
    {"Madrid", 5, 18.6, "Clear"}
};

void print_weather(City city) {
    printf("%s, %s: %s %.*s\n", city.name,
           city.temperature > 25 ? "It's hot!" : "It's cold!",
           city.weather, 4, "rain");
}

void update_weather(City* city) {
    int rand_num = rand() % 5;
    switch (rand_num) {
        case 0: strcpy(city->weather, "Rainy"); break;
        case 1: strcpy(city->weather, "Sunny"); break;
        case 2: strcpy(city->weather, "Cloudy"); break;
        case 3: strcpy(city->weather, "Snowy"); break;
        case 4: strcpy(city->weather, "Clear"); break;
    }
}

int main() {
    srand(time(NULL));
    City current_weather[WEATHER_SIZE];

    for (int i = 0; i < WEATHER_SIZE; i++) {
        int city_id = rand() % CITIES_SIZE;
        City city = cities[city_id];
        current_weather[i] = city;
        update_weather(&city);
    }

    for (int i = 0; i < WEATHER_SIZE; i++) {
        print_weather(current_weather[i]);
    }

    return 0;
}