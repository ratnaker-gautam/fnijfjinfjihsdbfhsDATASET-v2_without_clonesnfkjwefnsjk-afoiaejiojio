//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: artistic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PLANET_COUNT 5
#define TIME_STEP 0.01 // seconds

// Structure to represent a planet
typedef struct {
    char name[20];
    double mass; // in kilograms
    double radius; // in meters
    double position[3]; // x, y, z coordinates
    double velocity[3]; // vx, vy, vz velocities
} Planet;

// Function to calculate the gravitational force exerted on planet p1 by planet p2
void calculateGravitationalForce(Planet *p1, Planet *p2, double force[3]) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance == 0) {
        force[0] = force[1] = force[2] = 0; // No force when planets overlap
        return;
    }

    double F = (G * p1->mass * p2->mass) / (distance * distance);
    force[0] = F * (dx / distance);
    force[1] = F * (dy / distance);
    force[2] = F * (dz / distance);
}

// Function to update the planet's position and velocity based on the forces acting on it
void updatePlanet(Planet *planet, double forces[3]) {
    // Calculate acceleration
    double ax = forces[0] / planet->mass;
    double ay = forces[1] / planet->mass;
    double az = forces[2] / planet->mass;

    // Update velocity
    planet->velocity[0] += ax * TIME_STEP;
    planet->velocity[1] += ay * TIME_STEP;
    planet->velocity[2] += az * TIME_STEP;

    // Update position
    planet->position[0] += planet->velocity[0] * TIME_STEP;
    planet->position[1] += planet->velocity[1] * TIME_STEP;
    planet->position[2] += planet->velocity[2] * TIME_STEP;
}

// Function to display the planet's current state
void displayPlanet(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("  Mass: %.2e kg\n", planet->mass);
    printf("  Radius: %.2f m\n", planet->radius);
    printf("  Position: (%.2f, %.2f, %.2f)\n", planet->position[0], planet->position[1], planet->position[2]);
    printf("  Velocity: (%.2f, %.2f, %.2f)\n\n", planet->velocity[0], planet->velocity[1], planet->velocity[2]);
}

// Function to simulate the gravitational interaction between planets
void simulate(Planet planets[]) {
    double forces[3];
    for (int t = 0; t < 1000; t++) { // 10 seconds of simulation at 0.01s interval
        for (int i = 0; i < PLANET_COUNT; i++) {
            forces[0] = forces[1] = forces[2] = 0; // Reset forces for each planet
            for (int j = 0; j < PLANET_COUNT; j++) {
                if (i != j) {
                    double force[3];
                    calculateGravitationalForce(&planets[i], &planets[j], force);
                    forces[0] += force[0];
                    forces[1] += force[1];
                    forces[2] += force[2];
                }
            }
            updatePlanet(&planets[i], forces);
            displayPlanet(&planets[i]);
        }
        printf("-------- Time: %.2fs --------\n", (t + 1) * TIME_STEP);
        printf("===========================================\n");
        usleep(500000); // Pause for half a second to visualize the output
    }
}

int main() {
    Planet planets[PLANET_COUNT] = {
        {"Earth", 5.972e24, 6371e3, {0, 0, 0}, {0, 0, 0}},
        {"Mars", 6.417e23, 3389.5e3, {2.279e11, 0, 0}, {0, 24007, 0}},
        {"Jupiter", 1.898e27, 69911e3, {7.785e11, 0, 0}, {0, 13070, 0}},
        {"Saturn", 5.683e26, 58232e3, {1.429e12, 0, 0}, {0, 9690, 0}},
        {"Venus", 4.867e24, 6051.8e3, {1.082e11, 0, 0}, {0, -35000, 0}}
    };

    printf("Welcome to the C Planet Gravity Simulation!\n");
    printf("===========================================\n");
    simulate(planets);

    return 0;
}