//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: intelligent
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 100
#define MAX_SHIPS 100

typedef struct {
    char name[32];
    int x, y, z;
    int size;
    int population;
    int resources;
} Planet;

typedef struct {
    char name[32];
    int x, y, z;
    int size;
    int luminosity;
} Star;

typedef struct {
    char name[32];
    int x, y, z;
    int size;
    int speed;
    int range;
} Ship;

Planet planets[MAX_PLANETS];
Star stars[MAX_STARS];
Ship ships[MAX_SHIPS];

int num_planets = 0;
int num_stars = 0;
int num_ships = 0;

void generate_universe() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;
        planets[i].size = rand() % 100;
        planets[i].population = rand() % 1000000;
        planets[i].resources = rand() % 10000;
        num_planets++;
    }

    for (int i = 0; i < MAX_STARS; i++) {
        sprintf(stars[i].name, "Star %d", i);
        stars[i].x = rand() % 1000;
        stars[i].y = rand() % 1000;
        stars[i].z = rand() % 1000;
        stars[i].size = rand() % 100;
        stars[i].luminosity = rand() % 10000;
        num_stars++;
    }

    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].x = rand() % 1000;
        ships[i].y = rand() % 1000;
        ships[i].z = rand() % 1000;
        ships[i].size = rand() % 100;
        ships[i].speed = rand() % 100;
        ships[i].range = rand() % 1000;
        num_ships++;
    }
}

void print_universe() {
    printf("Planets:\n");
    for (int i = 0; i < num_planets; i++) {
        printf("  %s: (%d, %d, %d) size %d, population %d, resources %d\n",
               planets[i].name, planets[i].x, planets[i].y, planets[i].z,
               planets[i].size, planets[i].population, planets[i].resources);
    }

    printf("Stars:\n");
    for (int i = 0; i < num_stars; i++) {
        printf("  %s: (%d, %d, %d) size %d, luminosity %d\n",
               stars[i].name, stars[i].x, stars[i].y, stars[i].z,
               stars[i].size, stars[i].luminosity);
    }

    printf("Ships:\n");
    for (int i = 0; i < num_ships; i++) {
        printf("  %s: (%d, %d, %d) size %d, speed %d, range %d\n",
               ships[i].name, ships[i].x, ships[i].y, ships[i].z,
               ships[i].size, ships[i].speed, ships[i].range);
    }
}

int main() {
    generate_universe();
    print_universe();

    return 0;
}