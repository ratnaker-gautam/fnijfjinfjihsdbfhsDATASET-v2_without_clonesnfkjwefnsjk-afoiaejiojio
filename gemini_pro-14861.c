//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 1000
#define MAX_SHIPS 100

typedef struct {
    char name[32];
    int x, y, z;
    int radius;
    int population;
    int resources;
} planet;

typedef struct {
    char name[32];
    int x, y, z;
    int luminosity;
    int temperature;
} star;

typedef struct {
    char name[32];
    int x, y, z;
    int speed;
    int range;
    int weapons;
    int shields;
} ship;

planet planets[MAX_PLANETS];
star stars[MAX_STARS];
ship ships[MAX_SHIPS];

int num_planets = 0;
int num_stars = 0;
int num_ships = 0;

void generate_universe() {
    int i;

    // Generate planets
    for (i = 0; i < MAX_PLANETS; i++) {
        // Generate planet name
        sprintf(planets[i].name, "Planet %d", i);

        // Generate planet position
        planets[i].x = rand() % 100000;
        planets[i].y = rand() % 100000;
        planets[i].z = rand() % 100000;

        // Generate planet radius
        planets[i].radius = rand() % 10000;

        // Generate planet population
        planets[i].population = rand() % 10000000;

        // Generate planet resources
        planets[i].resources = rand() % 10000000;
    }

    // Generate stars
    for (i = 0; i < MAX_STARS; i++) {
        // Generate star name
        sprintf(stars[i].name, "Star %d", i);

        // Generate star position
        stars[i].x = rand() % 1000000;
        stars[i].y = rand() % 1000000;
        stars[i].z = rand() % 1000000;

        // Generate star luminosity
        stars[i].luminosity = rand() % 1000000;

        // Generate star temperature
        stars[i].temperature = rand() % 1000000;
    }

    // Generate ships
    for (i = 0; i < MAX_SHIPS; i++) {
        // Generate ship name
        sprintf(ships[i].name, "Ship %d", i);

        // Generate ship position
        ships[i].x = rand() % 1000000;
        ships[i].y = rand() % 1000000;
        ships[i].z = rand() % 1000000;

        // Generate ship speed
        ships[i].speed = rand() % 1000;

        // Generate ship range
        ships[i].range = rand() % 10000;

        // Generate ship weapons
        ships[i].weapons = rand() % 1000;

        // Generate ship shields
        ships[i].shields = rand() % 1000;
    }

    num_planets = MAX_PLANETS;
    num_stars = MAX_STARS;
    num_ships = MAX_SHIPS;
}

void print_universe() {
    int i;

    // Print planets
    for (i = 0; i < num_planets; i++) {
        printf("Planet %d:\n", i);
        printf("  Name: %s\n", planets[i].name);
        printf("  Position: (%d, %d, %d)\n", planets[i].x, planets[i].y, planets[i].z);
        printf("  Radius: %d\n", planets[i].radius);
        printf("  Population: %d\n", planets[i].population);
        printf("  Resources: %d\n", planets[i].resources);
    }

    // Print stars
    for (i = 0; i < num_stars; i++) {
        printf("Star %d:\n", i);
        printf("  Name: %s\n", stars[i].name);
        printf("  Position: (%d, %d, %d)\n", stars[i].x, stars[i].y, stars[i].z);
        printf("  Luminosity: %d\n", stars[i].luminosity);
        printf("  Temperature: %d\n", stars[i].temperature);
    }

    // Print ships
    for (i = 0; i < num_ships; i++) {
        printf("Ship %d:\n", i);
        printf("  Name: %s\n", ships[i].name);
        printf("  Position: (%d, %d, %d)\n", ships[i].x, ships[i].y, ships[i].z);
        printf("  Speed: %d\n", ships[i].speed);
        printf("  Range: %d\n", ships[i].range);
        printf("  Weapons: %d\n", ships[i].weapons);
        printf("  Shields: %d\n", ships[i].shields);
    }
}

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Generate universe
    generate_universe();

    // Print universe
    print_universe();

    return 0;
}