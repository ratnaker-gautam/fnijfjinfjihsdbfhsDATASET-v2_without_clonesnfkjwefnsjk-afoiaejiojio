//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define G 6.67430e-11 // Universal gravitational constant
#define PI 3.14159265358979323846

typedef struct {
    double mass;      // Mass of the celestial body
    double radius;    // Radius of the celestial body
    double x, y;      // Current position (x, y)
    double vx, vy;    // Current velocity (vx, vy)
} CelestialBody;

// Function to calculate the gravitational force between two bodies
void calculate_gravity(CelestialBody *body1, CelestialBody *body2, double *fx, double *fy) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Avoid division by zero

    double force = G * body1->mass * body2->mass / (distance * distance);
    *fx = force * (dx / distance); // Calculate force vector
    *fy = force * (dy / distance);
}

// Function to update the positions of celestial bodies
void update_positions(CelestialBody *bodies, int num_bodies, double time_step) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * time_step;
        bodies[i].y += bodies[i].vy * time_step;
    }
}

// Function to simulate and display the system
void simulate(CelestialBody *bodies, int num_bodies, double time_step, int steps) {
    for (int t = 0; t < steps; t++) {
        double fx[num_bodies], fy[num_bodies];

        // Reset forces
        for (int i = 0; i < num_bodies; i++) {
            fx[i] = 0;
            fy[i] = 0;
        }

        // Calculate gravitational forces
        for (int i = 0; i < num_bodies; i++) {
            for (int j = 0; j < num_bodies; j++) {
                if (i != j) {
                    double fxs, fys;
                    calculate_gravity(&bodies[i], &bodies[j], &fxs, &fys);
                    fx[i] += fxs; 
                    fy[i] += fys;
                }
            }
        }

        // Update velocities based on forces
        for (int i = 0; i < num_bodies; i++) {
            bodies[i].vx += (fx[i] / bodies[i].mass) * time_step;
            bodies[i].vy += (fy[i] / bodies[i].mass) * time_step;
        }

        // Update positions
        update_positions(bodies, num_bodies, time_step);

        // Clear console and display positions
        printf("\033[H\033[J"); // Linux terminal command to clear screen
        for (int i = 0; i < num_bodies; i++) {
            printf("Body %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n", i,
                   bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
        }

        usleep(100000); // Sleep for a while to visualize the simulation
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int num_bodies = 5; // Number of celestial bodies
    CelestialBody *bodies = malloc(num_bodies * sizeof(CelestialBody));
    
    if (bodies == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    // Initialize celestial bodies with random masses and positions
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].mass = (rand() % 100 + 1) * 1e24; // Random mass between 1e24 and 1e26 kg
        bodies[i].radius = (rand() % 10 + 1); // Random radius between 1 and 10 km
        bodies[i].x = (rand() % 1000) - 500;  // Random position within a 1000x1000 area
        bodies[i].y = (rand() % 1000) - 500;  
        bodies[i].vx = (rand() % 200 - 100) * 1000; // Random velocity
        bodies[i].vy = (rand() % 200 - 100) * 1000; 
    }

    // Run the simulation for 100 steps with a time step of 1 second
    simulate(bodies, num_bodies, 1, 100);

    free(bodies); // Free allocated memory
    return 0;
}