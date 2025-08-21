//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define UNIVERSE_SIZE 10000
#define STAR_TYPES 5
#define PLANET_TYPES 10
#define MAX_PLANETS 10

typedef struct {
    char *name;
    int x, y, z;
    int type;
} Star;

typedef struct {
    char *name;
    int x, y, z;
    int type;
    int star;
} Planet;

Star stars[UNIVERSE_SIZE];
Planet planets[UNIVERSE_SIZE * MAX_PLANETS];

void generateUniverse() {
    srand(time(NULL));

    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        stars[i].name = malloc(16);
        sprintf(stars[i].name, "Star %d", i);
        stars[i].x = rand() % 10000 - 5000;
        stars[i].y = rand() % 10000 - 5000;
        stars[i].z = rand() % 10000 - 5000;
        stars[i].type = rand() % STAR_TYPES;
    }

    for (int i = 0; i < UNIVERSE_SIZE * MAX_PLANETS; i++) {
        planets[i].name = malloc(16);
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 10000 - 5000;
        planets[i].y = rand() % 10000 - 5000;
        planets[i].z = rand() % 10000 - 5000;
        planets[i].type = rand() % PLANET_TYPES;
        planets[i].star = rand() % UNIVERSE_SIZE;
    }
}

void printUniverse() {
    for (int i = 0; i < UNIVERSE_SIZE; i++) {
        printf("Star %d: %s, (%d, %d, %d), type %d\n", i, stars[i].name, stars[i].x, stars[i].y, stars[i].z, stars[i].type);
    }

    for (int i = 0; i < UNIVERSE_SIZE * MAX_PLANETS; i++) {
        printf("Planet %d: %s, (%d, %d, %d), type %d, star %d\n", i, planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].type, planets[i].star);
    }
}

int main() {
    generateUniverse();
    printUniverse();
    return 0;
}