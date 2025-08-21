//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 100
#define MIN_PLANET_MASS 0.0001
#define MAX_PLANET_MASS 100.0
#define GRAVITY_CONSTANT 6.674e-11
#define TIME_STEP 0.1

// Structure to represent a planet
struct Planet {
    double x;
    double y;
    double z;
    double mass;
    int color;
};

// Function to simulate the movement of planets
void simulate_movement(struct Planet* planets, int num_planets) {
    int i;
    for (i = 0; i < num_planets; i++) {
        double dx = planets[i].mass * GRAVITY_CONSTANT / pow(planets[i].x - planets[i].y, 2);
        double dy = planets[i].mass * GRAVITY_CONSTANT / pow(planets[i].x - planets[i].z, 2);
        double dz = planets[i].mass * GRAVITY_CONSTANT / pow(planets[i].y - planets[i].z, 2);

        planets[i].x += dx * TIME_STEP;
        planets[i].y += dy * TIME_STEP;
        planets[i].z += dz * TIME_STEP;
    }
}

// Function to draw planets
void draw_planets(struct Planet* planets, int num_planets) {
    int i;
    printf("Drawing planets\n");
    for (i = 0; i < num_planets; i++) {
        if (planets[i].color == 0)
            printf("Planet %d (0, 0, 0)\n", i);
        else if (planets[i].color == 1)
            printf("Planet %d (1, 0, 0)\n", i);
        else if (planets[i].color == 2)
            printf("Planet %d (0, 1, 0)\n", i);
        else if (planets[i].color == 3)
            printf("Planet %d (0, 0, 1)\n", i);
        else if (planets[i].color == 4)
            printf("Planet %d (1, 1, 1)\n", i);
        else
            printf("Planet %d (0, 0, 0)\n", i);
    }
}

// Main function
int main() {
    struct Planet planets[MAX_PLANETS];
    int num_planets = 0;

    // Ask user for number of planets
    printf("How many planets? ");
    scanf("%d", &num_planets);

    // Ask user for mass of each planet
    for (int i = 0; i < num_planets; i++) {
        printf("Mass of planet %d: ", i + 1);
        scanf("%lf", &planets[i].mass);
    }

    // Ask user for color of each planet
    for (int i = 0; i < num_planets; i++) {
        printf("Color of planet %d: ", i + 1);
        scanf("%d", &planets[i].color);
    }

    // Generate random positions for planets
    srand(time(NULL));
    for (int i = 0; i < num_planets; i++) {
        planets[i].x = rand() / (RAND_MAX + 1.0);
        planets[i].y = rand() / (RAND_MAX + 1.0);
        planets[i].z = rand() / (RAND_MAX + 1.0);
    }

    // Simulate movement of planets
    simulate_movement(planets, num_planets);

    // Draw planets
    draw_planets(planets, num_planets);

    return 0;
}