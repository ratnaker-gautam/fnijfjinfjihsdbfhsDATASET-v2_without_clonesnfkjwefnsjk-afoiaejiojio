//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets
#define TIME_STEP 3600 // Time step in seconds (1 hour)
#define SIMULATION_TIME 86400 // Total simulation time in seconds (1 day)

typedef struct {
    char name[20];
    double mass;     // Mass in kg
    double radius;   // Distance from the sun in meters
    double velocity; // Velocity in m/s
    double position; // Current position in meters
    double acceleration; // Acceleration due to gravity
} Planet;

void initialize_planets(Planet *planets) {
    // Initialize planets with arbitrary values
    // Planet name, mass (kg), radius (m), initial velocity (m/s)
    Planet temp[] = {
        {"Mercury", 3.285e23, 5.791e10, 47.87, 0, 0},
        {"Venus", 4.867e24, 1.082e11, 35.02, 0, 0},
        {"Earth", 5.972e24, 1.496e11, 29.78, 0, 0},
        {"Mars", 6.417e23, 2.279e11, 24.07, 0, 0},
        {"Jupiter", 1.898e27, 7.785e11, 13.07, 0, 0}
    };
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i] = temp[i];
        planets[i].position = planets[i].radius; // Setting initial position at radius
        planets[i].acceleration = 0;
    }
}

void compute_gravity(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].acceleration = 0.0; // Reset acceleration
        
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double distance = fabs(planets[j].position - planets[i].position);
                if (distance > 0) {
                    planets[i].acceleration += (G * planets[j].mass) / (distance * distance);
                }
            }
        }
    }
}

void update_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocity and position using simple Euler integration
        planets[i].velocity += planets[i].acceleration * TIME_STEP;
        planets[i].position += planets[i].velocity * TIME_STEP;
    }
}

void print_planet_info(Planet *planets, int step) {
    printf("---- Time Step: %d ----\n", step);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s, Position: %.2e m, Velocity: %.2f m/s\n",
               planets[i].name, planets[i].position, planets[i].velocity);
    }
}

int main() {
    Planet *planets = malloc(NUM_PLANETS * sizeof(Planet));
    if (planets == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    initialize_planets(planets);

    int steps = SIMULATION_TIME / TIME_STEP;
    for (int step = 0; step < steps; step++) {
        compute_gravity(planets);
        update_positions(planets);
        print_planet_info(planets, step);
    }

    free(planets);
    return EXIT_SUCCESS;
}