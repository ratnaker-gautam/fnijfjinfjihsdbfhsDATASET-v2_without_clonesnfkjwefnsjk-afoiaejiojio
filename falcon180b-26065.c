//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_ALIENS 5
#define MAX_OBJECTS 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    char name[20];
    Point location;
} Planet;

typedef struct {
    char name[20];
    Point location;
    int health;
} Alien;

typedef struct {
    char name[20];
    Point location;
} Object;

void generatePlanets() {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        Planet planet = {"Planet " + i, {rand() % 50, rand() % 50}};
        printf("Planet %d: %s at (%d, %d)\n", i + 1, planet.name, planet.location.x, planet.location.y);
    }
}

void generateAliens() {
    int i;
    for (i = 0; i < MAX_ALIENS; i++) {
        Alien alien = {"Alien " + i, {rand() % 50, rand() % 50}, rand() % 100};
        printf("Alien %d: %s at (%d, %d) with %d health\n", i + 1, alien.name, alien.location.x, alien.location.y, alien.health);
    }
}

void generateObjects() {
    int i;
    for (i = 0; i < MAX_OBJECTS; i++) {
        Object object = {"Object " + i, {rand() % 50, rand() % 50}};
        printf("Object %d: %s at (%d, %d)\n", i + 1, object.name, object.location.x, object.location.y);
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Space Adventure!\n");

    generatePlanets();
    generateAliens();
    generateObjects();

    return 0;
}