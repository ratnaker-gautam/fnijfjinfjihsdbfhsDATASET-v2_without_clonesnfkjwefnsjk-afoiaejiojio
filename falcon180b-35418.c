//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_STARS 1000
#define MAX_PLANETS 100
#define MAX_ALIENS 50
#define MAX_SECTORS 10

typedef struct {
    int x, y;
} Vector2D;

typedef struct {
    int x, y, z;
} Vector3D;

typedef struct {
    char name[64];
    int size;
    int temperature;
    int resources;
} Planet;

typedef struct {
    char name[64];
    int strength;
    int intelligence;
    int aggression;
} Alien;

Planet planets[MAX_PLANETS];
Alien aliens[MAX_ALIENS];

void generatePlanets() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].name[0] = '\0';
        planets[i].size = rand() % 101;
        planets[i].temperature = rand() % 101;
        planets[i].resources = rand() % 101;
    }
}

void generateAliens() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].name[0] = '\0';
        aliens[i].strength = rand() % 101;
        aliens[i].intelligence = rand() % 101;
        aliens[i].aggression = rand() % 101;
    }
}

void generateStars() {
    srand(time(NULL));
    for (int i = 0; i < MAX_STARS; i++) {
        Vector3D star;
        star.x = rand() % 101 - 50;
        star.y = rand() % 101 - 50;
        star.z = rand() % 101 - 50;
        printf("Star %d: (%d, %d, %d)\n", i + 1, star.x, star.y, star.z);
    }
}

void generateSectors() {
    srand(time(NULL));
    for (int i = 0; i < MAX_SECTORS; i++) {
        Vector3D sector;
        sector.x = rand() % 101 - 50;
        sector.y = rand() % 101 - 50;
        sector.z = rand() % 101 - 50;
        printf("Sector %d: (%d, %d, %d)\n", i + 1, sector.x, sector.y, sector.z);
    }
}

int main() {
    generatePlanets();
    generateAliens();
    generateStars();
    generateSectors();

    return 0;
}