//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_TEMP_CHANGE 10

typedef struct {
    char name[50];
    int temperature;
    int humidity;
} City;

void initCities(City* cities, int numCities) {
    for (int i = 0; i < numCities; i++) {
        sprintf(cities[i].name, "City %d", i + 1);
        cities[i].temperature = rand() % 41 + 1;
        cities[i].humidity = rand() % 101;
    }
}

void printCities(City* cities, int numCities) {
    for (int i = 0; i < numCities; i++) {
        printf("%s: Temperature %d, Humidity %d\n", cities[i].name, cities[i].temperature, cities[i].humidity);
    }
}

void simulateWeather(City* cities, int numCities, int days) {
    srand(time(NULL));

    for (int i = 0; i < numCities; i++) {
        cities[i].temperature += rand() % MAX_TEMP_CHANGE - MAX_TEMP_CHANGE / 2;
        cities[i].humidity += rand() % MAX_TEMP_CHANGE - MAX_TEMP_CHANGE / 2;

        if (cities[i].temperature > 50 || cities[i].temperature < 0) {
            cities[i].temperature = rand() % 41 + 1;
        }

        if (cities[i].humidity > 100 || cities[i].humidity < 0) {
            cities[i].humidity = rand() % 101;
        }
    }
}

int main() {
    City cities[MAX_CITIES];
    int numCities = rand() % MAX_CITIES + 1;

    initCities(cities, numCities);
    printf("Initial weather conditions:\n");
    printCities(cities, numCities);

    int days = rand() % 31 + 1;
    simulateWeather(cities, numCities, days);

    printf("\nWeather conditions after %d days:\n", days);
    printCities(cities, numCities);

    return 0;
}