//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_TEMP_RANGE 100

typedef struct {
    char name[50];
    int x, y;
    int temperature;
} City;

City cities[MAX_CITIES];

void initCities() {
    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].temperature = rand() % MAX_TEMP_RANGE + 1;
    }
}

void printCity(City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
}

void simulateWeather() {
    int i, j;
    for (i = 0; i < MAX_CITIES; i++) {
        for (j = 0; j < MAX_CITIES; j++) {
            if (i!= j) {
                if (cities[i].temperature > cities[j].temperature) {
                    cities[j].temperature += 1;
                } else if (cities[i].temperature < cities[j].temperature) {
                    cities[i].temperature -= 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initCities();

    int numCities = rand() % MAX_CITIES + 1;
    printf("Number of cities: %d\n", numCities);

    int i;
    for (i = 0; i < numCities; i++) {
        printf("City %d:\n", i + 1);
        printCity(cities[i]);
    }

    simulateWeather();

    for (i = 0; i < numCities; i++) {
        printf("City %d:\n", i + 1);
        printCity(cities[i]);
    }

    return 0;
}