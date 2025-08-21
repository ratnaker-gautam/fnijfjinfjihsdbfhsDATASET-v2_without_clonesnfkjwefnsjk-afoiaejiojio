//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STARS 1000
#define MAX_PLANETS 100
#define MAX_STATIONS 50

typedef struct {
    char name[32];
    int x, y, z;
    int type; // 0=star, 1=planet, 2=station
} celestial_body;

typedef struct {
    celestial_body bodies[MAX_STARS + MAX_PLANETS + MAX_STATIONS];
    int num_stars, num_planets, num_stations;
} universe;

universe generate_universe() {
    universe u;

    // Initialize the random number generator
    srand(time(NULL));

    // Generate the stars
    for (int i = 0; i < MAX_STARS; i++) {
        snprintf(u.bodies[i].name, sizeof(u.bodies[i].name), "Star %d", i);
        u.bodies[i].x = rand() % 10000 - 5000;
        u.bodies[i].y = rand() % 10000 - 5000;
        u.bodies[i].z = rand() % 10000 - 5000;
        u.bodies[i].type = 0;
    }

    // Generate the planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        snprintf(u.bodies[MAX_STARS + i].name, sizeof(u.bodies[MAX_STARS + i].name), "Planet %d", i);
        u.bodies[MAX_STARS + i].x = rand() % 10000 - 5000;
        u.bodies[MAX_STARS + i].y = rand() % 10000 - 5000;
        u.bodies[MAX_STARS + i].z = rand() % 10000 - 5000;
        u.bodies[MAX_STARS + i].type = 1;
    }

    // Generate the stations
    for (int i = 0; i < MAX_STATIONS; i++) {
        snprintf(u.bodies[MAX_STARS + MAX_PLANETS + i].name, sizeof(u.bodies[MAX_STARS + MAX_PLANETS + i].name), "Station %d", i);
        u.bodies[MAX_STARS + MAX_PLANETS + i].x = rand() % 10000 - 5000;
        u.bodies[MAX_STARS + MAX_PLANETS + i].y = rand() % 10000 - 5000;
        u.bodies[MAX_STARS + MAX_PLANETS + i].z = rand() % 10000 - 5000;
        u.bodies[MAX_STARS + MAX_PLANETS + i].type = 2;
    }

    u.num_stars = MAX_STARS;
    u.num_planets = MAX_PLANETS;
    u.num_stations = MAX_STATIONS;

    return u;
}

void print_universe(universe u) {
    printf("Universe contains:\n");
    for (int i = 0; i < u.num_stars; i++) {
        printf("  * Star %s at (%d, %d, %d)\n", u.bodies[i].name, u.bodies[i].x, u.bodies[i].y, u.bodies[i].z);
    }
    for (int i = 0; i < u.num_planets; i++) {
        printf("  * Planet %s at (%d, %d, %d)\n", u.bodies[MAX_STARS + i].name, u.bodies[MAX_STARS + i].x, u.bodies[MAX_STARS + i].y, u.bodies[MAX_STARS + i].z);
    }
    for (int i = 0; i < u.num_stations; i++) {
        printf("  * Station %s at (%d, %d, %d)\n", u.bodies[MAX_STARS + MAX_PLANETS + i].name, u.bodies[MAX_STARS + MAX_PLANETS + i].x, u.bodies[MAX_STARS + MAX_PLANETS + i].y, u.bodies[MAX_STARS + MAX_PLANETS + i].z);
    }
}

int main() {
    universe u = generate_universe();
    print_universe(u);
    return 0;
}