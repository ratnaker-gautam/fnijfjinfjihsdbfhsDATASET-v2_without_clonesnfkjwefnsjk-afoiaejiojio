//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CITIES 100
#define MAX_DAYS 30

typedef struct {
    char name[20];
    int temperature;
    int humidity;
} City;

void generateRandomCity(City* city) {
    city->temperature = rand() % 40 + 1;
    city->humidity = rand() % 100;
    sprintf(city->name, "City %d", rand() % 1000);
}

void printCity(City city) {
    printf("City: %s\n", city.name);
    printf("Temperature: %d\n", city.temperature);
    printf("Humidity: %d\n", city.humidity);
}

int main() {
    srand(time(0));

    City cities[MAX_CITIES];
    int numCities = rand() % MAX_CITIES + 1;

    for (int i = 0; i < numCities; i++) {
        generateRandomCity(&cities[i]);
    }

    int numDays = rand() % MAX_DAYS + 1;

    for (int i = 0; i < numDays; i++) {
        for (int j = 0; j < numCities; j++) {
            cities[j].temperature = (cities[j].temperature + rand() % 5 - 2) % 40 + 1;
            cities[j].humidity = (cities[j].humidity + rand() % 10 - 5) % 100;
        }

        printf("Day %d:\n", i + 1);
        for (int j = 0; j < numCities; j++) {
            printCity(cities[j]);
        }
        printf("\n");
    }

    return 0;
}