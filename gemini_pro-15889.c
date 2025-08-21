//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_PLANETS 100
#define N_STARS 1000
#define N_SHIPS 10

typedef struct {
    char name[32];
    int x, y, z;
    int radius;
    int color;
} planet;

typedef struct {
    char name[32];
    int x, y, z;
    int radius;
    int color;
    int temperature;
} star;

typedef struct {
    char name[32];
    int x, y, z;
    int speed;
    int direction;
    int owner;
} ship;

planet planets[N_PLANETS];
star stars[N_STARS];
ship ships[N_SHIPS];

int main() {
    // Initialize the random number generator.
    srand(time(NULL));

    // Create the planets.
    for (int i = 0; i < N_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i);
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;
        planets[i].radius = rand() % 100;
        planets[i].color = rand() % 0xFFFFFF;
    }

    // Create the stars.
    for (int i = 0; i < N_STARS; i++) {
        sprintf(stars[i].name, "Star %d", i);
        stars[i].x = rand() % 10000;
        stars[i].y = rand() % 10000;
        stars[i].z = rand() % 10000;
        stars[i].radius = rand() % 1000;
        stars[i].color = rand() % 0xFFFFFF;
        stars[i].temperature = rand() % 10000;
    }

    // Create the ships.
    for (int i = 0; i < N_SHIPS; i++) {
        sprintf(ships[i].name, "Ship %d", i);
        ships[i].x = rand() % 10000;
        ships[i].y = rand() % 10000;
        ships[i].z = rand() % 10000;
        ships[i].speed = rand() % 100;
        ships[i].direction = rand() % 360;
        ships[i].owner = rand() % 10;
    }

    // Print the planets, stars, and ships.
    for (int i = 0; i < N_PLANETS; i++) {
        printf("Planet: %s, x: %d, y: %d, z: %d, radius: %d, color: %06X\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].radius, planets[i].color);
    }
    for (int i = 0; i < N_STARS; i++) {
        printf("Star: %s, x: %d, y: %d, z: %d, radius: %d, color: %06X, temperature: %d\n", stars[i].name, stars[i].x, stars[i].y, stars[i].z, stars[i].radius, stars[i].color, stars[i].temperature);
    }
    for (int i = 0; i < N_SHIPS; i++) {
        printf("Ship: %s, x: %d, y: %d, z: %d, speed: %d, direction: %d, owner: %d\n", ships[i].name, ships[i].x, ships[i].y, ships[i].z, ships[i].speed, ships[i].direction, ships[i].owner);
    }

    return 0;
}