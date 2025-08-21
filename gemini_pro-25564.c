//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GALAXIES 100
#define STAR_SYSTEMS 10
#define PLANETS 10

typedef struct {
    int x, y, z;
} point;

typedef struct {
    char name[30];
    point pos;
    int num_stars;
} galaxy;

typedef struct {
    char name[30];
    point pos;
    galaxy *galaxy;
    int num_planets;
} star_system;

typedef struct {
    char name[30];
    point pos;
    star_system *star_system;
    int population;
} planet;

galaxy galaxies[GALAXIES];
star_system star_systems[STAR_SYSTEMS];
planet planets[PLANETS];

void init() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the galaxies
    for (int i = 0; i < GALAXIES; i++) {
        sprintf(galaxies[i].name, "Galaxy %d", i);
        galaxies[i].pos = (point){rand() % 1000, rand() % 1000, rand() % 1000};
        galaxies[i].num_stars = rand() % 100;
    }

    // Initialize the star systems
    for (int i = 0; i < STAR_SYSTEMS; i++) {
        sprintf(star_systems[i].name, "Star System %d", i);
        star_systems[i].pos = (point){rand() % 100, rand() % 100, rand() % 100};
        star_systems[i].galaxy = &galaxies[rand() % GALAXIES];
        star_systems[i].num_planets = rand() % 10;
    }

    // Initialize the planets
    for (int i = 0; i < PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].pos = (point){rand() % 10, rand() % 10, rand() % 10};
        planets[i].star_system = &star_systems[rand() % STAR_SYSTEMS];
        planets[i].population = rand() % 1000000;
    }
}

void print_universe() {
    // Print the galaxies
    printf("Galaxies:\n");
    for (int i = 0; i < GALAXIES; i++) {
        printf("  %s: %d stars\n", galaxies[i].name, galaxies[i].num_stars);
    }
    printf("\n");

    // Print the star systems
    printf("Star Systems:\n");
    for (int i = 0; i < STAR_SYSTEMS; i++) {
        printf("  %s: %d planets, in galaxy %s\n", star_systems[i].name, star_systems[i].num_planets, star_systems[i].galaxy->name);
    }
    printf("\n");

    // Print the planets
    printf("Planets:\n");
    for (int i = 0; i < PLANETS; i++) {
        printf("  %s: population %d, in star system %s\n", planets[i].name, planets[i].population, planets[i].star_system->name);
    }
}

int main() {
    // Initialize the universe
    init();

    // Print the universe
    print_universe();

    return 0;
}