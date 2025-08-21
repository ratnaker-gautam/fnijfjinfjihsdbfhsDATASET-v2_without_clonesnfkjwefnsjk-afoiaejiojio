//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS 3
#define PLANET_COUNT 4
#define SIMULATION_TIME 100
#define TIME_STEP 0.1

typedef struct {
    double radius;      // Orbit radius
    double angle;       // Current angle in radians
    double speed;       // Angular speed
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){5.0, 0.0, 0.1}; // Planet 1
    planets[1] = (Planet){8.0, 0.0, 0.05}; // Planet 2
    planets[2] = (Planet){11.0, 0.0, 0.033}; // Planet 3
    planets[3] = (Planet){14.0, 0.0, 0.025}; // Planet 4
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].angle += planets[i].speed * TIME_STEP;
    }
}

void display_positions(Planet planets[]) {
    printf("\033[H\033[J"); // Clear screen
    printf("Solar System Simulation\n");
    printf("Sun at (0, 0)\n");
    for (int i = 0; i < PLANET_COUNT; i++) {
        double x = planets[i].radius * cos(planets[i].angle);
        double y = planets[i].radius * sin(planets[i].angle);
        printf("Planet %d at (%.2f, %.2f)\n", i + 1, x, y);
    }
}

int main() {
    Planet planets[PLANET_COUNT];
    initialize_planets(planets);

    for (int t = 0; t < SIMULATION_TIME; t++) {
        display_positions(planets);
        update_planets(planets);
        usleep(100000); // Sleep for 0.1 seconds for a smoother output
    }

    return 0;
}