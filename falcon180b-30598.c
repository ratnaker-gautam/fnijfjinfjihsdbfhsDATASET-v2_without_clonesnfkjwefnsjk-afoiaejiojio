//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ALIENS 20

typedef struct {
    char name[20];
    int population;
    int resources;
} Planet;

typedef struct {
    char name[20];
    int strength;
} Alien;

Planet planets[MAX_PLANETS];
Alien aliens[MAX_ALIENS];

void generatePlanets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].population = rand() % 1000 + 1;
        planets[i].resources = rand() % 1000 + 1;
        sprintf(planets[i].name, "Planet %d", i + 1);
    }
}

void generateAliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].strength = rand() % 100 + 1;
        sprintf(aliens[i].name, "Alien %d", i + 1);
    }
}

void printPlanets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%s: Population %d, Resources %d\n", planets[i].name, planets[i].population, planets[i].resources);
    }
}

void printAliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        printf("%s: Strength %d\n", aliens[i].name, aliens[i].strength);
    }
}

int main() {
    srand(time(NULL));

    generatePlanets();
    generateAliens();

    printf("Space Adventure:\n");
    printPlanets();
    printAliens();

    return 0;
}