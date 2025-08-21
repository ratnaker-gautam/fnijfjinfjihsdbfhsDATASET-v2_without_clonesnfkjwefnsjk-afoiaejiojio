//Code Llama-13B DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PLANET_COUNT 9
#define ORBIT_COUNT 10

typedef struct {
    char name[32];
    double mass;
    double radius;
    double distance;
    double orbit_speed;
} Planet;

typedef struct {
    char name[32];
    Planet *planets[ORBIT_COUNT];
} Orbit;

void print_planet_info(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Mass: %f\n", planet->mass);
    printf("Radius: %f\n", planet->radius);
    printf("Distance from Sun: %f\n", planet->distance);
    printf("Orbit speed: %f\n", planet->orbit_speed);
}

void print_orbit_info(Orbit *orbit) {
    printf("Orbit: %s\n", orbit->name);
    for (int i = 0; i < ORBIT_COUNT; i++) {
        printf("  Planet: %s\n", orbit->planets[i]->name);
    }
}

int main() {
    srand(time(NULL));

    Planet planets[PLANET_COUNT] = {
        { "Mercury", 3.302e23, 2440.0, 57.9, 47.36 },
        { "Venus", 4.869e24, 6051.8, 108.2, 35.02 },
        { "Earth", 5.972e24, 6371.0, 149.6, 29.78 },
        { "Mars", 6.419e23, 3396.2, 227.9, 24.07 },
        { "Jupiter", 1.898e27, 71492.0, 778.3, 13.07 },
        { "Saturn", 5.684e26, 60268.0, 1433.5, 9.45 },
        { "Uranus", 8.681e25, 25559.0, 2977.9, 7.18 },
        { "Neptune", 1.024e26, 24764.0, 4953.1, 6.88 },
        { "Pluto", 1.303e22, 1137.0, 59.5, 19.58 }
    };

    Orbit orbits[ORBIT_COUNT] = {
        { "Mercury", &planets[0] },
        { "Venus", &planets[1] },
        { "Earth", &planets[2] },
        { "Mars", &planets[3] },
        { "Jupiter", &planets[4] },
        { "Saturn", &planets[5] },
        { "Uranus", &planets[6] },
        { "Neptune", &planets[7] },
        { "Pluto", &planets[8] }
    };

    for (int i = 0; i < PLANET_COUNT; i++) {
        print_planet_info(&planets[i]);
    }

    for (int i = 0; i < ORBIT_COUNT; i++) {
        print_orbit_info(&orbits[i]);
    }

    return 0;
}