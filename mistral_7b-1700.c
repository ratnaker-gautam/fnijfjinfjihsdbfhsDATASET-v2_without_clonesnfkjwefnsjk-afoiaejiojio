//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define CITIES_COUNT 5
#define WEATHER_STATES_COUNT 5
#define MIN_TEMP -20.0
#define MAX_TEMP 50.0

typedef struct {
    char name[20];
    float temperature;
} City;

void print_city_weather(City* city) {
    printf("%s: %.2f°C\n", city->name, city->temperature);
}

City cities[CITIES_COUNT];

void init_cities() {
    strcpy(cities[0].name, "Moscow");
    cities[0].temperature = 30.5;

    strcpy(cities[1].name, "New York");
    cities[1].temperature = 15.3;

    strcpy(cities[2].name, "Sydney");
    cities[2].temperature = 22.7;

    strcpy(cities[3].name, "Tokyo");
    cities[3].temperature = 25.1;

    strcpy(cities[4].name, "Rio de Janeiro");
    cities[4].temperature = 32.6;
}

void simulate_weather(City* cities, int days) {
    srand(time(NULL));

    for (int day = 0; day < days; day++) {
        for (int i = 0; i < CITIES_COUNT; i++) {
            cities[i].temperature += (rand() % 10 + 1) * 0.5 - 2.5;
            if (cities[i].temperature < MIN_TEMP)
                cities[i].temperature = MIN_TEMP;
            if (cities[i].temperature > MAX_TEMP)
                cities[i].temperature = MAX_TEMP;
        }
        printf("\nDay %d:\n", day + 1);
        for (int i = 0; i < CITIES_COUNT; i++) {
            print_city_weather(&cities[i]);
        }
        printf("\n");
    }
}

int main() {
    init_cities();
    simulate_weather(cities, 7);
    return 0;
}