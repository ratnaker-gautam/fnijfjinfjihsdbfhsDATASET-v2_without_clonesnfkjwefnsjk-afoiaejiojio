//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STARS 1000
#define MAX_PLANETS 100

struct star {
    float x, y, z;
    float mass;
    float radius;
    float luminosity;
    float temperature;
};

struct planet {
    float x, y, z;
    float mass;
    float radius;
    float eccentricity;
    float semi_major_axis;
    struct star* star;
};

struct universe {
    int num_stars;
    struct star stars[MAX_STARS];
    int num_planets;
    struct planet planets[MAX_PLANETS];
};

struct universe generate_universe() {
    struct universe universe;
    universe.num_stars = rand() % MAX_STARS;
    for (int i = 0; i < universe.num_stars; i++) {
        universe.stars[i].x = (rand() % 10000) / 100.0f;
        universe.stars[i].y = (rand() % 10000) / 100.0f;
        universe.stars[i].z = (rand() % 10000) / 100.0f;
        universe.stars[i].mass = (rand() % 1000) + 1.0f;
        universe.stars[i].radius = sqrt(universe.stars[i].mass) * 1000.0f;
        universe.stars[i].luminosity = pow(universe.stars[i].mass, 3.5f) * 10.0f;
        universe.stars[i].temperature = 5778.0f * pow(universe.stars[i].mass, 0.1f);
    }

    universe.num_planets = rand() % MAX_PLANETS;
    for (int i = 0; i < universe.num_planets; i++) {
        universe.planets[i].x = (rand() % 10000) / 100.0f;
        universe.planets[i].y = (rand() % 10000) / 100.0f;
        universe.planets[i].z = (rand() % 10000) / 100.0f;
        universe.planets[i].mass = (rand() % 100) + 1.0f;
        universe.planets[i].radius = sqrt(universe.planets[i].mass) * 1000.0f;
        universe.planets[i].eccentricity = (rand() % 1000) / 1000.0f;
        universe.planets[i].semi_major_axis = (rand() % 10000) / 100.0f;
        universe.planets[i].star = &universe.stars[rand() % universe.num_stars];
    }

    return universe;
}

void print_universe(struct universe universe) {
    printf("Universe:\n");
    for (int i = 0; i < universe.num_stars; i++) {
        printf("Star %d:\n", i);
        printf("  x: %.2f\n", universe.stars[i].x);
        printf("  y: %.2f\n", universe.stars[i].y);
        printf("  z: %.2f\n", universe.stars[i].z);
        printf("  mass: %.2f\n", universe.stars[i].mass);
        printf("  radius: %.2f\n", universe.stars[i].radius);
        printf("  luminosity: %.2f\n", universe.stars[i].luminosity);
        printf("  temperature: %.2f\n", universe.stars[i].temperature);
    }

    for (int i = 0; i < universe.num_planets; i++) {
        printf("Planet %d:\n", i);
        printf("  x: %.2f\n", universe.planets[i].x);
        printf("  y: %.2f\n", universe.planets[i].y);
        printf("  z: %.2f\n", universe.planets[i].z);
        printf("  mass: %.2f\n", universe.planets[i].mass);
        printf("  radius: %.2f\n", universe.planets[i].radius);
        printf("  eccentricity: %.2f\n", universe.planets[i].eccentricity);
        printf("  semi_major_axis: %.2f\n", universe.planets[i].semi_major_axis);
        printf("  star: %d\n", universe.planets[i].star - universe.stars);
    }
}

int main() {
    struct universe universe = generate_universe();
    print_universe(universe);
    return 0;
}