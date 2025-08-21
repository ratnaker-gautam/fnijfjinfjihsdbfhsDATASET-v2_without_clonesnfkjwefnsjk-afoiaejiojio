//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_BODIES 8
#define SIMULATION_STEPS 100
#define ORBIT_RADIUS 10

typedef struct {
    char name[20];
    float distance; // distance from the sun
    float angle; // current angle in radians
    float speed; // angular speed
} CelestialBody;

void initializeBodies(CelestialBody bodies[]) {
    // Initializing the celestial bodies
    const char *names[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    const float distances[] = {1, 1.5, 2, 3, 5, 8, 12, 15}; // simplified distances for better display
    const float speeds[] = {0.24, 0.615, 1.0, 0.53, 0.083, 0.033, 0.012, 0.006}; // relative speeds

    for (int i = 0; i < NUM_BODIES; i++) {
        snprintf(bodies[i].name, 20, "%s", names[i]);
        bodies[i].distance = distances[i] * ORBIT_RADIUS;
        bodies[i].angle = 0;
        bodies[i].speed = speeds[i];
    }
}

void updatePositions(CelestialBody bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].angle += bodies[i].speed * 0.1; // Update angle based on speed and time step
        if (bodies[i].angle >= 2 * M_PI) {
            bodies[i].angle -= 2 * M_PI; // Keep angle in range [0, 2*PI]
        }
    }
}

void drawSolarSystem(const CelestialBody bodies[]) {
    // Clear the console
    printf("\033[H\033[J"); // ANSI escape sequence to clear screen

    // Print the Sun
    printf("☉\n");
    printf("\nOrbiting Bodies:\n");

    for (int i = 0; i < NUM_BODIES; i++) {
        float x = bodies[i].distance * cos(bodies[i].angle);
        float y = bodies[i].distance * sin(bodies[i].angle);
        
        // Print each body in its position relative to the sun
        printf("%s: (%6.2f, %6.2f)\n", bodies[i].name, x, y);
    }
    printf("\n\n");
}

int main() {
    CelestialBody bodies[NUM_BODIES];
    initializeBodies(bodies);

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        updatePositions(bodies);
        drawSolarSystem(bodies);
        usleep(200000); // Sleep for 0.2 seconds
    }

    return 0;
}