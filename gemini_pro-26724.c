//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of stars in the universe
#define NUM_STARS 1000

// Define the maximum size of a star
#define MAX_STAR_SIZE 100

// Define the maximum number of planets per star
#define MAX_PLANETS_PER_STAR 10

// Define the maximum size of a planet
#define MAX_PLANET_SIZE 10

// Define the maximum number of moons per planet
#define MAX_MOONS_PER_PLANET 10

// Define the maximum size of a moon
#define MAX_MOON_SIZE 10

// Define the structure of a star
typedef struct {
    int size; // The size of the star
    int x; // The x-coordinate of the star
    int y; // The y-coordinate of the star
    int z; // The z-coordinate of the star
} star;

// Define the structure of a planet
typedef struct {
    int size; // The size of the planet
    int x; // The x-coordinate of the planet
    int y; // The y-coordinate of the planet
    int z; // The z-coordinate of the planet
    int star; // The index of the star that the planet orbits
} planet;

// Define the structure of a moon
typedef struct {
    int size; // The size of the moon
    int x; // The x-coordinate of the moon
    int y; // The y-coordinate of the moon
    int z; // The z-coordinate of the moon
    int planet; // The index of the planet that the moon orbits
} moon;

// Create the universe
star stars[NUM_STARS];
planet planets[NUM_STARS * MAX_PLANETS_PER_STAR];
moon moons[NUM_STARS * MAX_PLANETS_PER_STAR * MAX_MOONS_PER_PLANET];

// Initialize the universe
void init_universe() {
    // Set the random seed
    srand(time(NULL));

    // Create the stars
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].size = rand() % MAX_STAR_SIZE + 1;
        stars[i].x = rand() % 10000 - 5000;
        stars[i].y = rand() % 10000 - 5000;
        stars[i].z = rand() % 10000 - 5000;
    }

    // Create the planets
    for (int i = 0; i < NUM_STARS * MAX_PLANETS_PER_STAR; i++) {
        planets[i].size = rand() % MAX_PLANET_SIZE + 1;
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
        planets[i].star = rand() % NUM_STARS;
    }

    // Create the moons
    for (int i = 0; i < NUM_STARS * MAX_PLANETS_PER_STAR * MAX_MOONS_PER_PLANET; i++) {
        moons[i].size = rand() % MAX_MOON_SIZE + 1;
        moons[i].x = rand() % 100 - 50;
        moons[i].y = rand() % 100 - 50;
        moons[i].z = rand() % 100 - 50;
        moons[i].planet = rand() % (NUM_STARS * MAX_PLANETS_PER_STAR);
    }
}

// Print the universe
void print_universe() {
    // Print the stars
    for (int i = 0; i < NUM_STARS; i++) {
        printf("Star %d:\n", i);
        printf("  Size: %d\n", stars[i].size);
        printf("  X: %d\n", stars[i].x);
        printf("  Y: %d\n", stars[i].y);
        printf("  Z: %d\n", stars[i].z);
        printf("\n");
    }

    // Print the planets
    for (int i = 0; i < NUM_STARS * MAX_PLANETS_PER_STAR; i++) {
        printf("Planet %d:\n", i);
        printf("  Size: %d\n", planets[i].size);
        printf("  X: %d\n", planets[i].x);
        printf("  Y: %d\n", planets[i].y);
        printf("  Z: %d\n", planets[i].z);
        printf("  Star: %d\n", planets[i].star);
        printf("\n");
    }

    // Print the moons
    for (int i = 0; i < NUM_STARS * MAX_PLANETS_PER_STAR * MAX_MOONS_PER_PLANET; i++) {
        printf("Moon %d:\n", i);
        printf("  Size: %d\n", moons[i].size);
        printf("  X: %d\n", moons[i].x);
        printf("  Y: %d\n", moons[i].y);
        printf("  Z: %d\n", moons[i].z);
        printf("  Planet: %d\n", moons[i].planet);
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the universe
    init_universe();

    // Print the universe
    print_universe();

    return 0;
}