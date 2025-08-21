//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_STARS 100
#define MAX_SHIPS 100

typedef struct {
    int x, y, z;
} point;

typedef struct {
    point location;
    float radius;
    float mass;
} planet;

typedef struct {
    point location;
    float radius;
    float luminosity;
} star;

typedef struct {
    point location;
    float velocity;
    int crew;
} ship;

planet planets[MAX_PLANETS];
star stars[MAX_STARS];
ship ships[MAX_SHIPS];

int main() {
    srand(time(NULL));

    // Generate planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].location.x = (rand() % 1000) - 500;
        planets[i].location.y = (rand() % 1000) - 500;
        planets[i].location.z = (rand() % 1000) - 500;
        planets[i].radius = (rand() % 100) + 10;
        planets[i].mass = (rand() % 10000) + 1000;
    }

    // Generate stars
    for (int i = 0; i < MAX_STARS; i++) {
        stars[i].location.x = (rand() % 10000) - 5000;
        stars[i].location.y = (rand() % 10000) - 5000;
        stars[i].location.z = (rand() % 10000) - 5000;
        stars[i].radius = (rand() % 1000) + 100;
        stars[i].luminosity = (rand() % 100000) + 10000;
    }

    // Generate ships
    for (int i = 0; i < MAX_SHIPS; i++) {
        ships[i].location.x = (rand() % 1000) - 500;
        ships[i].location.y = (rand() % 1000) - 500;
        ships[i].location.z = (rand() % 1000) - 500;
        ships[i].velocity = (rand() % 100) + 10;
        ships[i].crew = (rand() % 100) + 10;
    }

    // Print results
    printf("Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("  Planet %d:\n", i);
        printf("    Location: (%d, %d, %d)\n", planets[i].location.x, planets[i].location.y, planets[i].location.z);
        printf("    Radius: %f\n", planets[i].radius);
        printf("    Mass: %f\n", planets[i].mass);
    }

    printf("\nStars:\n");
    for (int i = 0; i < MAX_STARS; i++) {
        printf("  Star %d:\n", i);
        printf("    Location: (%d, %d, %d)\n", stars[i].location.x, stars[i].location.y, stars[i].location.z);
        printf("    Radius: %f\n", stars[i].radius);
        printf("    Luminosity: %f\n", stars[i].luminosity);
    }

    printf("\nShips:\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("  Ship %d:\n", i);
        printf("    Location: (%d, %d, %d)\n", ships[i].location.x, ships[i].location.y, ships[i].location.z);
        printf("    Velocity: %f\n", ships[i].velocity);
        printf("    Crew: %d\n", ships[i].crew);
    }

    return 0;
}