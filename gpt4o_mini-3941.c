//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets
#define TIME_STEP 0.01 // Time step in seconds
#define TOTAL_TIME 10.0 // Total simulation time in seconds

typedef struct {
    char name[20];
    double mass; // in kg
    double x, y; // position (in meters)
    double vx, vy; // velocity (in m/s)
} Planet;

void calculate_gravitational_forces(Planet planets[], double forces[][2]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[i][0] = 0; // Reset forces in x direction
        forces[i][1] = 0; // Reset forces in y direction

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                double force = G * (planets[i].mass * planets[j].mass) / (distance * distance);
                
                // Calculate direction of the force
                forces[i][0] += force * dx / distance; // Force in x direction
                forces[i][1] += force * dy / distance; // Force in y direction
            }
        }
    }
}

void update_planets(Planet planets[], double forces[][2]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocities
        planets[i].vx += forces[i][0] / planets[i].mass * TIME_STEP;
        planets[i].vy += forces[i][1] / planets[i].mass * TIME_STEP;

        // Update positions
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }
}

void print_statistics(Planet planets[], double time) {
    printf("Time: %.2f seconds\n", time);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position(%.2f, %.2f), Velocity(%.2f, %.2f)\n", 
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, 0, 0, 0, 30},   // Position: (0,0), Velocity: (0,30) m/s
        {"Mars", 6.417e23, 227940000000, 0, 0, 24}, // Truly far from Earth
        {"Venus", 4.867e24, 108200000000, 0, 0, 35},
        {"Jupiter", 1.898e27, 778500000000, 0, 0, 13},
        {"Saturn", 5.683e26, 1433500000000, 0, 0, 10}
    };

    double forces[NUM_PLANETS][2]; // Store forces for each planet
    double simulation_time = 0.0; // Start simulation time

    // Seed for random number generation
    srand(time(NULL));

    printf("Gravitational Simulation Starting...\n");
    
    for (simulation_time = 0; simulation_time < TOTAL_TIME; simulation_time += TIME_STEP) {
        calculate_gravitational_forces(planets, forces);
        update_planets(planets, forces);
        print_statistics(planets, simulation_time);
    }

    printf("Simulation Ended.\n");
    return 0;
}