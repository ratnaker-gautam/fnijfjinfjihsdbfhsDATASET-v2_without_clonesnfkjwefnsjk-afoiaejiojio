//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 100
#define MAX_SHIPS 10

struct Planet {
    char name[32];
    int x, y;
    int size;
    int population;
    int resources;
};

struct Star {
    char name[32];
    int x, y;
    int size;
    int luminosity;
};

struct Ship {
    char name[32];
    int x, y;
    int speed;
    int range;
    int fuel;
};

struct Universe {
    struct Planet planets[MAX_PLANETS];
    struct Star stars[MAX_STARS];
    struct Ship ships[MAX_SHIPS];
    int num_planets;
    int num_stars;
    int num_ships;
};

void generate_universe(struct Universe *universe) {
    srand(time(NULL));

    // Generate planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(universe->planets[i].name, "Planet %d", i);
        universe->planets[i].x = rand() % 1000;
        universe->planets[i].y = rand() % 1000;
        universe->planets[i].size = rand() % 100;
        universe->planets[i].population = rand() % 1000000;
        universe->planets[i].resources = rand() % 1000000;
    }

    // Generate stars
    for (int i = 0; i < MAX_STARS; i++) {
        sprintf(universe->stars[i].name, "Star %d", i);
        universe->stars[i].x = rand() % 1000;
        universe->stars[i].y = rand() % 1000;
        universe->stars[i].size = rand() % 100;
        universe->stars[i].luminosity = rand() % 1000000;
    }

    // Generate ships
    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(universe->ships[i].name, "Ship %d", i);
        universe->ships[i].x = rand() % 1000;
        universe->ships[i].y = rand() % 1000;
        universe->ships[i].speed = rand() % 100;
        universe->ships[i].range = rand() % 1000;
        universe->ships[i].fuel = rand() % 10000;
    }

    universe->num_planets = MAX_PLANETS;
    universe->num_stars = MAX_STARS;
    universe->num_ships = MAX_SHIPS;
}

void print_universe(struct Universe *universe) {
    printf("Universe:\n");
    for (int i = 0; i < universe->num_planets; i++) {
        printf("Planet %s: (%d, %d), size %d, population %d, resources %d\n",
            universe->planets[i].name, universe->planets[i].x, universe->planets[i].y,
            universe->planets[i].size, universe->planets[i].population, universe->planets[i].resources);
    }
    for (int i = 0; i < universe->num_stars; i++) {
        printf("Star %s: (%d, %d), size %d, luminosity %d\n",
            universe->stars[i].name, universe->stars[i].x, universe->stars[i].y,
            universe->stars[i].size, universe->stars[i].luminosity);
    }
    for (int i = 0; i < universe->num_ships; i++) {
        printf("Ship %s: (%d, %d), speed %d, range %d, fuel %d\n",
            universe->ships[i].name, universe->ships[i].x, universe->ships[i].y,
            universe->ships[i].speed, universe->ships[i].range, universe->ships[i].fuel);
    }
}

int main() {
    struct Universe universe;

    generate_universe(&universe);
    print_universe(&universe);

    return 0;
}