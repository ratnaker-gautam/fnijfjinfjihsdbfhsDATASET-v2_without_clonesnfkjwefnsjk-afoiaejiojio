//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum size of the galaxy
#define GALAXY_SIZE 100

// Define the number of stars in the galaxy
#define NUM_STARS 1000

// Define the number of planets per star
#define NUM_PLANETS 10

// Define the structure of a star
typedef struct {
    int x;
    int y;
    int z;
    int mass;
    int temperature;
    int luminosity;
} star;

// Define the structure of a planet
typedef struct {
    int x;
    int y;
    int z;
    int mass;
    int radius;
    int atmosphere;
    int temperature;
} planet;

// Define the structure of the galaxy
typedef struct {
    star stars[NUM_STARS];
    planet planets[NUM_STARS * NUM_PLANETS];
} galaxy;

// Generate a random galaxy
galaxy generate_galaxy() {
    galaxy g;

    // Generate the stars
    for (int i = 0; i < NUM_STARS; i++) {
        g.stars[i].x = rand() % GALAXY_SIZE;
        g.stars[i].y = rand() % GALAXY_SIZE;
        g.stars[i].z = rand() % GALAXY_SIZE;
        g.stars[i].mass = rand() % 1000;
        g.stars[i].temperature = rand() % 10000;
        g.stars[i].luminosity = rand() % 10000;
    }

    // Generate the planets
    for (int i = 0; i < NUM_STARS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            g.planets[i * NUM_PLANETS + j].x = rand() % GALAXY_SIZE;
            g.planets[i * NUM_PLANETS + j].y = rand() % GALAXY_SIZE;
            g.planets[i * NUM_PLANETS + j].z = rand() % GALAXY_SIZE;
            g.planets[i * NUM_PLANETS + j].mass = rand() % 100;
            g.planets[i * NUM_PLANETS + j].radius = rand() % 100;
            g.planets[i * NUM_PLANETS + j].atmosphere = rand() % 100;
            g.planets[i * NUM_PLANETS + j].temperature = rand() % 1000;
        }
    }

    return g;
}

// Print the galaxy
void print_galaxy(galaxy g) {
    // Print the stars
    for (int i = 0; i < NUM_STARS; i++) {
        printf("Star %d: (%d, %d, %d)\n", i, g.stars[i].x, g.stars[i].y, g.stars[i].z);
    }

    // Print the planets
    for (int i = 0; i < NUM_STARS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            printf("Planet %d: (%d, %d, %d)\n", i * NUM_PLANETS + j, g.planets[i * NUM_PLANETS + j].x, g.planets[i * NUM_PLANETS + j].y, g.planets[i * NUM_PLANETS + j].z);
        }
    }
}

int main() {
    // Generate a random galaxy
    galaxy g = generate_galaxy();

    // Print the galaxy
    print_galaxy(g);

    return 0;
}