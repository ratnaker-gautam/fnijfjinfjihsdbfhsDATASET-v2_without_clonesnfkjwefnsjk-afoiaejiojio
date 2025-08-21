//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 100

struct planet {
    char name[20];
    double x, y, z;
    int type;
    int radius;
    int population;
    int resources;
};

struct star {
    char name[20];
    double x, y, z;
    int type;
    int radius;
    int luminosity;
};

struct spaceship {
    char name[20];
    double x, y, z;
    int speed;
    int fuel;
    int cargo;
};

struct universe {
    struct planet planets[MAX_PLANETS];
    struct star stars[MAX_STARS];
    struct spaceship spaceships[10];
};

struct universe generate_universe() {
    struct universe universe;

    // Generate planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(universe.planets[i].name, "Planet%d", i);
        universe.planets[i].x = rand() % 1000;
        universe.planets[i].y = rand() % 1000;
        universe.planets[i].z = rand() % 1000;
        universe.planets[i].type = rand() % 3;
        universe.planets[i].radius = rand() % 100;
        universe.planets[i].population = rand() % 1000000;
        universe.planets[i].resources = rand() % 1000000;
    }

    // Generate stars
    for (int i = 0; i < MAX_STARS; i++) {
        sprintf(universe.stars[i].name, "Star%d", i);
        universe.stars[i].x = rand() % 1000;
        universe.stars[i].y = rand() % 1000;
        universe.stars[i].z = rand() % 1000;
        universe.stars[i].type = rand() % 3;
        universe.stars[i].radius = rand() % 100;
        universe.stars[i].luminosity = rand() % 1000000;
    }

    // Generate spaceships
    for (int i = 0; i < 10; i++) {
        sprintf(universe.spaceships[i].name, "Spaceship%d", i);
        universe.spaceships[i].x = rand() % 1000;
        universe.spaceships[i].y = rand() % 1000;
        universe.spaceships[i].z = rand() % 1000;
        universe.spaceships[i].speed = rand() % 100;
        universe.spaceships[i].fuel = rand() % 1000;
        universe.spaceships[i].cargo = rand() % 1000;
    }

    return universe;
}

void print_universe(struct universe universe) {
    // Print planets
    printf("Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("  %s: (%.2f, %.2f, %.2f), type %d, radius %d, population %d, resources %d\n",
               universe.planets[i].name,
               universe.planets[i].x,
               universe.planets[i].y,
               universe.planets[i].z,
               universe.planets[i].type,
               universe.planets[i].radius,
               universe.planets[i].population,
               universe.planets[i].resources);
    }

    // Print stars
    printf("Stars:\n");
    for (int i = 0; i < MAX_STARS; i++) {
        printf("  %s: (%.2f, %.2f, %.2f), type %d, radius %d, luminosity %d\n",
               universe.stars[i].name,
               universe.stars[i].x,
               universe.stars[i].y,
               universe.stars[i].z,
               universe.stars[i].type,
               universe.stars[i].radius,
               universe.stars[i].luminosity);
    }

    // Print spaceships
    printf("Spaceships:\n");
    for (int i = 0; i < 10; i++) {
        printf("  %s: (%.2f, %.2f, %.2f), speed %d, fuel %d, cargo %d\n",
               universe.spaceships[i].name,
               universe.spaceships[i].x,
               universe.spaceships[i].y,
               universe.spaceships[i].z,
               universe.spaceships[i].speed,
               universe.spaceships[i].fuel,
               universe.spaceships[i].cargo);
    }
}

int main() {
    srand(time(NULL));

    struct universe universe = generate_universe();
    print_universe(universe);

    return 0;
}