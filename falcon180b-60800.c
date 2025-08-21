//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_ATTACKS 1000
#define MAX_CITIES 100

typedef struct {
    char name[20];
    int population;
    double defense;
} City;

typedef struct {
    char name[20];
    int population;
    int attacks;
} Alien;

void initCities(City* cities) {
    int i;
    for (i = 0; i < MAX_CITIES; i++) {
        cities[i].population = rand() % 100000 + 1;
        cities[i].defense = rand() % 100 + 1;
        sprintf(cities[i].name, "City %d", i+1);
    }
}

void initAliens(Alien* aliens) {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        aliens[i].population = rand() % 100000 + 1;
        aliens[i].attacks = 0;
        sprintf(aliens[i].name, "Alien %d", i+1);
    }
}

void simulateInvasion(City* cities, Alien* aliens) {
    int i, j;
    for (i = 0; i < MAX_ALIENS; i++) {
        for (j = 0; j < MAX_CITIES; j++) {
            if (aliens[i].population > cities[j].population) {
                cities[j].population -= aliens[i].population;
                aliens[i].population -= cities[j].defense;
                aliens[i].attacks++;
            } else {
                aliens[i].population -= cities[j].defense;
            }
        }
    }
}

void printResults(City* cities, Alien* aliens) {
    int i, j;
    for (i = 0; i < MAX_CITIES; i++) {
        printf("City %s has %d citizens remaining.\n", cities[i].name, cities[i].population);
    }
    for (i = 0; i < MAX_ALIENS; i++) {
        printf("Alien %s launched %d attacks and has %d citizens remaining.\n", aliens[i].name, aliens[i].attacks, aliens[i].population);
    }
}

int main() {
    srand(time(NULL));
    City cities[MAX_CITIES];
    Alien aliens[MAX_ALIENS];

    initCities(cities);
    initAliens(aliens);

    simulateInvasion(cities, aliens);

    printResults(cities, aliens);

    return 0;
}