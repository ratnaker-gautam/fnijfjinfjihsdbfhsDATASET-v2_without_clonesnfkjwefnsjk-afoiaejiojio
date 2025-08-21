//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int z;
} point3d;

typedef struct {
    point3d position;
    point3d velocity;
} ship;

typedef struct {
    point3d position;
    float radius;
} planet;

#define NUM_STARS 50
#define NUM_PLANETS 10
#define NUM_SHIPS 5

void generate_stars(point3d *stars, int num_stars) {
    for (int i = 0; i < num_stars; i++) {
        stars[i].x = rand() % 1000;
        stars[i].y = rand() % 1000;
        stars[i].z = rand() % 1000;
    }
}

void generate_planets(planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].position.x = rand() % 1000;
        planets[i].position.y = rand() % 1000;
        planets[i].position.z = rand() % 1000;
        planets[i].radius = rand() % 100;
    }
}

void generate_ships(ship *ships, int num_ships) {
    for (int i = 0; i < num_ships; i++) {
        ships[i].position.x = rand() % 1000;
        ships[i].position.y = rand() % 1000;
        ships[i].position.z = rand() % 1000;
        ships[i].velocity.x = 0;
        ships[i].velocity.y = 0;
        ships[i].velocity.z = 0;
    }
}

void update_ships(ship *ships, int num_ships) {
    for (int i = 0; i < num_ships; i++) {
        ships[i].position.x += ships[i].velocity.x;
        ships[i].position.y += ships[i].velocity.y;
        ships[i].position.z += ships[i].velocity.z;
    }
}

void render(point3d *stars, int num_stars, planet *planets, int num_planets, ship *ships, int num_ships) {
    // Clear the screen
    printf("\033[2J");

    // Draw the stars
    for (int i = 0; i < num_stars; i++) {
        printf("*");
    }

    // Draw the planets
    for (int i = 0; i < num_planets; i++) {
        printf("O");
    }

    // Draw the ships
    for (int i = 0; i < num_ships; i++) {
        printf("X");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the stars
    point3d stars[NUM_STARS];
    generate_stars(stars, NUM_STARS);

    // Create the planets
    planet planets[NUM_PLANETS];
    generate_planets(planets, NUM_PLANETS);

    // Create the ships
    ship ships[NUM_SHIPS];
    generate_ships(ships, NUM_SHIPS);

    // Main game loop
    while (1) {
        // Update the ships
        update_ships(ships, NUM_SHIPS);

        // Render the scene
        render(stars, NUM_STARS, planets, NUM_PLANETS, ships, NUM_SHIPS);
    }

    return 0;
}