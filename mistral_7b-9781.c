//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CITIES_COUNT 5
#define MIN_TEMP -20.0
#define MAX_TEMP 50.0

typedef struct {
    char name[30];
    double temperature;
} City;

void update_temperature(City* city);
void print_cities(City cities[]);

int main() {
    srand(time(NULL));
    City cities[CITIES_COUNT];

    for (int i = 0; i < CITIES_COUNT; i++) {
        strcpy(cities[i].name, "City");
        cities[i].temperature = MIN_TEMP;
    }

    for (int day = 0; day < 10; day++) {
        printf("\nDay %d:\n", day + 1);
        print_cities(cities);

        for (int i = 0; i < CITIES_COUNT; i++) {
            update_temperature(&cities[i]);
        }
    }

    print_cities(cities);

    return 0;
}

void update_temperature(City* city) {
    double delta = (MAX_TEMP - MIN_TEMP) * ((double)rand() / RAND_MAX);
    city->temperature += delta;

    if (city->temperature > MAX_TEMP) {
        city->temperature = MAX_TEMP;
    } else if (city->temperature < MIN_TEMP) {
        city->temperature = MIN_TEMP;
    }
}

void print_cities(City cities[]) {
    for (int i = 0; i < CITIES_COUNT; i++) {
        printf("%s: %.2f°C\n", cities[i].name, cities[i].temperature);
    }
}