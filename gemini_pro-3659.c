//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_STARS 1000
#define MAX_PLANETS 100
#define MAX_MOONS 10

typedef struct {
    char *name;
    double x, y, z;
    double mass;
    double radius;
} celestial_body;

celestial_body stars[MAX_STARS];
celestial_body planets[MAX_PLANETS];
celestial_body moons[MAX_MOONS];

int num_stars = 0;
int num_planets = 0;
int num_moons = 0;

void generate_stars() {
    srand(time(NULL));

    for (int i = 0; i < MAX_STARS; i++) {
        stars[i].name = malloc(10 * sizeof(char));
        sprintf(stars[i].name, "Star %d", i);

        stars[i].x = rand() % 1000;
        stars[i].y = rand() % 1000;
        stars[i].z = rand() % 1000;

        stars[i].mass = rand() % 1000;
        stars[i].radius = rand() % 10;

        num_stars++;
    }
}

void generate_planets() {
    srand(time(NULL));

    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].name = malloc(10 * sizeof(char));
        sprintf(planets[i].name, "Planet %d", i);

        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;

        planets[i].mass = rand() % 100;
        planets[i].radius = rand() % 10;

        num_planets++;
    }
}

void generate_moons() {
    srand(time(NULL));

    for (int i = 0; i < MAX_MOONS; i++) {
        moons[i].name = malloc(10 * sizeof(char));
        sprintf(moons[i].name, "Moon %d", i);

        moons[i].x = rand() % 1000;
        moons[i].y = rand() % 1000;
        moons[i].z = rand() % 1000;

        moons[i].mass = rand() % 10;
        moons[i].radius = rand() % 10;

        num_moons++;
    }
}

void print_stars() {
    for (int i = 0; i < num_stars; i++) {
        printf("Star: %s\n", stars[i].name);
        printf("  Position: (%.1f, %.1f, %.1f)\n", stars[i].x, stars[i].y, stars[i].z);
        printf("  Mass: %.1f\n", stars[i].mass);
        printf("  Radius: %.1f\n\n", stars[i].radius);
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("  Position: (%.1f, %.1f, %.1f)\n", planets[i].x, planets[i].y, planets[i].z);
        printf("  Mass: %.1f\n", planets[i].mass);
        printf("  Radius: %.1f\n\n", planets[i].radius);
    }
}

void print_moons() {
    for (int i = 0; i < num_moons; i++) {
        printf("Moon: %s\n", moons[i].name);
        printf("  Position: (%.1f, %.1f, %.1f)\n", moons[i].x, moons[i].y, moons[i].z);
        printf("  Mass: %.1f\n", moons[i].mass);
        printf("  Radius: %.1f\n\n", moons[i].radius);
    }
}

int main() {
    generate_stars();
    generate_planets();
    generate_moons();

    print_stars();
    print_planets();
    print_moons();

    return 0;
}