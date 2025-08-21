//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define G 6.67430e-11  // Gravitational constant
#define NUM_PLANETS 5  // Number of planets in the simulation
#define TIME_STEP 1e3  // Time step in seconds
#define SIMULATION_DURATION 500000  // Total time for the simulation in seconds

typedef struct {
    char name[20];
    double mass;      // in kg
    double position[2]; // x, y coordinates in meters
    double velocity[2]; // vx, vy in meters/second
} Planet;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23; // kg
    planets[0].position[0] = 0; // x
    planets[0].position[1] = 0; // y
    planets[0].velocity[0] = 47.36e3; // m/s
    planets[0].velocity[1] = 0;

    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e24; // kg
    planets[1].position[0] = 0; // x
    planets[1].position[1] = 0; // y
    planets[1].velocity[0] = 35.02e3; // m/s
    planets[1].velocity[1] = 0;

    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24; // kg
    planets[2].position[0] = 1.496e11; // x
    planets[2].position[1] = 0; // y
    planets[2].velocity[0] = 29.78e3; // m/s
    planets[2].velocity[1] = 0;

    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.417e23; // kg
    planets[3].position[0] = 2.279e11; // x
    planets[3].position[1] = 0; // y
    planets[3].velocity[0] = 24.077e3; // m/s
    planets[3].velocity[1] = 0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27; // kg
    planets[4].position[0] = 7.785e11; // x
    planets[4].position[1] = 0; // y
    planets[4].velocity[0] = 13.07e3; // m/s
    planets[4].velocity[1] = 0;
}

void update_velocity(Planet* p1, Planet* p2) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    // Gravitational force calculation
    if (distance > 0) {
        double force = (G * p1->mass * p2->mass) / (distance * distance);
        double acceleration1 = force / p1->mass;
        double acceleration2 = force / p2->mass;
        
        // Update velocity
        p1->velocity[0] += acceleration1 * (dx / distance) * TIME_STEP;
        p1->velocity[1] += acceleration1 * (dy / distance) * TIME_STEP;
        p2->velocity[0] -= acceleration2 * (dx / distance) * TIME_STEP;
        p2->velocity[1] -= acceleration2 * (dy / distance) * TIME_STEP;
    }
}

void update_position(Planet* planet) {
    planet->position[0] += planet->velocity[0] * TIME_STEP;
    planet->position[1] += planet->velocity[1] * TIME_STEP;
}

void display_positions(Planet planets[]) {
    printf("\nCurrent Positions of Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%.2e, %.2e)\n", planets[i].name, planets[i].position[0], planets[i].position[1]);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    int steps = SIMULATION_DURATION / TIME_STEP;

    for (int t = 0; t < steps; t++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = i + 1; j < NUM_PLANETS; j++) {
                update_velocity(&planets[i], &planets[j]);
            }
        }
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_position(&planets[i]);
        }
        display_positions(planets);
        usleep(500000); // Sleep for half a second to visualize the movement
    }

    return 0;
}