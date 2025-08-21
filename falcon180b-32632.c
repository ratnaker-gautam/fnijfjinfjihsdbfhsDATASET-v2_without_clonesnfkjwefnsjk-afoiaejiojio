//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CITIES 10
#define NUM_DAYS 7

typedef struct {
    char name[20];
    int temperature;
} City;

void generateRandomCity(City* city) {
    strcpy(city->name, "City ");
    sprintf(&city->name[5], "%d", rand() % 1000);
    city->temperature = rand() % 40 + 1;
}

void generateRandomCities(City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        generateRandomCity(&cities[i]);
    }
}

void printCity(const City* city) {
    printf("%s: %d\n", city->name, city->temperature);
}

void printCities(const City cities[NUM_CITIES]) {
    for (int i = 0; i < NUM_CITIES; i++) {
        printCity(&cities[i]);
    }
}

int main() {
    srand(time(NULL));

    City cities[NUM_CITIES];
    generateRandomCities(cities);

    for (int day = 1; day <= NUM_DAYS; day++) {
        printf("Day %d:\n", day);
        printCities(cities);
        printf("\n");

        for (int i = 0; i < NUM_CITIES; i++) {
            cities[i].temperature += rand() % 5 - 2;
            if (cities[i].temperature < 1) {
                cities[i].temperature = 1;
            } else if (cities[i].temperature > 40) {
                cities[i].temperature = 40;
            }
        }
    }

    return 0;
}