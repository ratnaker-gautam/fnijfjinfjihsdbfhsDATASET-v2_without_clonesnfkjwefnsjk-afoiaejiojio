//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 3
#define TIME_STEP 1    // Seconds for the simulation step
#define SIMULATION_TIME 10 // Total time for the simulation in seconds

typedef struct {
    char name[20];
    double mass; // in kg
    double x;    // x position in meters
    double y;    // y position in meters
    double vx;   // x velocity in meters/second
    double vy;   // y velocity in meters/second
} Planet;

void calculate_gravity(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double ax = 0, ay = 0;

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);

                // Avoid division by zero
                if (distance != 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                    ax += force * dx / (distance * planets[i].mass);
                    ay += force * dy / (distance * planets[i].mass);
                }
            }
        }

        // Update velocity
        planets[i].vx += ax * TIME_STEP;
        planets[i].vy += ay * TIME_STEP;
    }
}

void update_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void print_planet_positions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%.2f, %.2f) velocity: (%.2f, %.2f)\n", 
                planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, 1.0e11, 0.0, 0.0, 30000.0},
        {"Mars", 6.417e23, 1.5e11, 0.0, 0.0, 24000.0},
        {"Venus", 4.867e24, 1.2e11, 0.0, 0.0, 35000.0}
    };

    for (int t = 0; t <= SIMULATION_TIME; t += TIME_STEP) {
        printf("Time: %d seconds\n", t);
        calculate_gravity(planets);
        update_positions(planets);
        print_planet_positions(planets);
        printf("\n");

        // Sleep to simulate real time (optional)
        usleep(500000); // wait for half a second
    }

    return 0;
}