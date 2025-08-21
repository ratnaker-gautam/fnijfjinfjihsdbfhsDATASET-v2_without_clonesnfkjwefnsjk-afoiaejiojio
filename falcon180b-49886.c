//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_ENEMIES 50

typedef struct {
    int x, y;
} Vector2;

typedef struct {
    char name[32];
    int population;
    int resources;
    Vector2 position;
} Planet;

typedef struct {
    char name[32];
    int health;
    Vector2 position;
} Enemy;

Planet planets[MAX_PLANETS];
Enemy enemies[MAX_ENEMIES];

int numPlanets = 0;
int numEnemies = 0;

void generatePlanets() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; ++i) {
        planets[i].population = rand() % 1000 + 1;
        planets[i].resources = rand() % 1000 + 1;
        planets[i].position.x = rand() % 1000 - 500;
        planets[i].position.y = rand() % 1000 - 500;

        if (numPlanets < MAX_PLANETS) {
            strcpy(planets[numPlanets].name, "Planet ");
            numPlanets++;
        }
    }
}

void generateEnemies() {
    srand(time(NULL));

    for (int i = 0; i < MAX_ENEMIES; ++i) {
        enemies[i].health = rand() % 100 + 1;
        enemies[i].position.x = rand() % 1000 - 500;
        enemies[i].position.y = rand() % 1000 - 500;

        if (numEnemies < MAX_ENEMIES) {
            strcpy(enemies[numEnemies].name, "Enemy ");
            numEnemies++;
        }
    }
}

void printPlanets() {
    for (int i = 0; i < numPlanets; ++i) {
        printf("Planet %s has %d population and %d resources.\n", planets[i].name, planets[i].population, planets[i].resources);
    }
}

void printEnemies() {
    for (int i = 0; i < numEnemies; ++i) {
        printf("Enemy %s has %d health.\n", enemies[i].name, enemies[i].health);
    }
}

int main() {
    generatePlanets();
    generateEnemies();

    printPlanets();
    printEnemies();

    return 0;
}