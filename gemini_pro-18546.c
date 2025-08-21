//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int x;
    int y;
    int size;
    int resources;
} Planet;

Planet planets[MAX_PLANETS];

void generate_planets() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        // Generate a random name for the planet
        for (int j = 0; j < MAX_NAME_LENGTH; j++) {
            planets[i].name[j] = (rand() % 26) + 'a';
        }

        // Generate a random position for the planet
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;

        // Generate a random size for the planet
        planets[i].size = rand() % 100;

        // Generate a random amount of resources on the planet
        planets[i].resources = rand() % 100;
    }
}

void print_planets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet %s: (%d, %d), size: %d, resources: %d\n", planets[i].name, planets[i].x, planets[i].y, planets[i].size, planets[i].resources);
    }
}

int main() {
    // Generate the planets
    generate_planets();

    // Print the planets
    print_planets();

    return 0;
}