//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define DT 1000 // Time step (s)

// Structure to represent a planet
typedef struct {
    double mass; // Mass (kg)
    double x; // X position (m)
    double y; // Y position (m)
    double z; // Z position (m)
    double vx; // X velocity (m/s)
    double vy; // Y velocity (m/s)
    double vz; // Z velocity (m/s)
} Planet;

// Function to calculate the force between two planets
void calcForce(Planet *p1, Planet *p2, double force[3]) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double dist = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * p1->mass * p2->mass / (dist * dist);
    force[0] = f * dx / dist;
    force[1] = f * dy / dist;
    force[2] = f * dz / dist;
}

// Function to update the velocity and position of a planet
void updatePlanet(Planet *p, double force[3]) {
    p->vx += force[0] * DT / p->mass;
    p->vy += force[1] * DT / p->mass;
    p->vz += force[2] * DT / p->mass;
    p->x += p->vx * DT;
    p->y += p->vy * DT;
    p->z += p->vz * DT;
}

// Main function
int main() {
    // Create the planets
    Planet sun = {1.989e30, 0, 0, 0, 0, 0, 0};
    Planet mercury = {3.30e23, 5.79e10, 0, 0, 0, 47400, 0};
    Planet venus = {4.87e24, 1.08e11, 0, 0, 0, 35000, 0};
    Planet earth = {5.97e24, 1.5e11, 0, 0, 0, 30000, 0};
    Planet mars = {6.42e23, 2.28e11, 0, 0, 0, 24000, 0};
    Planet jupiter = {1.899e27, 7.78e11, 0, 0, 0, 13000, 0};
    Planet saturn = {5.685e26, 1.43e12, 0, 0, 0, 9000, 0};
    Planet uranus = {8.682e25, 2.87e12, 0, 0, 0, 6800, 0};
    Planet neptune = {1.024e26, 4.5e12, 0, 0, 0, 5400, 0};

    // Create an array of planets
    Planet planets[] = {sun, mercury, venus, earth, mars, jupiter, saturn, uranus, neptune};
    int numPlanets = sizeof(planets) / sizeof(planets[0]);

    // Initialize the forces on each planet
    double forces[numPlanets][3];
    for (int i = 0; i < numPlanets; i++) {
        for (int j = 0; j < 3; j++) {
            forces[i][j] = 0;
        }
    }

    // Main simulation loop
    int numTimesteps = 10000;
    for (int t = 0; t < numTimesteps; t++) {
        // Calculate the forces on each planet
        for (int i = 0; i < numPlanets; i++) {
            for (int j = 0; j < numPlanets; j++) {
                if (i != j) {
                    calcForce(&planets[i], &planets[j], forces[i]);
                }
            }
        }

        // Update the velocity and position of each planet
        for (int i = 0; i < numPlanets; i++) {
            updatePlanet(&planets[i], forces[i]);
        }
    }

    // Print the final positions of the planets
    printf("Final positions of the planets:\n");
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}