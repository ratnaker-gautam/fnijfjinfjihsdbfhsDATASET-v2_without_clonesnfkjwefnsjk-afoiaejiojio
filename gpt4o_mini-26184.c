//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 0.1  // Time step for simulation updates
#define NUM_BODIES 5   // Number of celestial bodies

// Structure to represent a celestial body
typedef struct {
    char name[20];
    double mass;      // Mass in kg
    double posX;      // Position X in meters
    double posY;      // Position Y in meters
    double velX;      // Velocity X in m/s
    double velY;      // Velocity Y in m/s
} CelestialBody;

// Function prototypes
void calculateForces(CelestialBody bodies[], double forces[][2]);
void updateBodies(CelestialBody bodies[], double forces[][2]);
void printPositions(const CelestialBody bodies[]);

int main() {
    CelestialBody bodies[NUM_BODIES] = {
        {"Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0},
        {"Moon", 7.348e22, 384400000.0, 0.0, 0.0, 1022.0},
        {"Mars", 6.4171e23, 227940000000.0, 0.0, 0.0, 24077.0},
        {"Venus", 4.8675e24, 108200000000.0, 0.0, 0.0, 35000.0},
        {"Jupiter", 1.8982e27, 778500000000.0, 0.0, 0.0, 13000.0}
    };

    double forces[NUM_BODIES][2]; // Forces acting on bodies

    printf("Starting gravitational simulation...\n");
    for (int step = 0; step < 100; ++step) { // Run for 100 steps
        calculateForces(bodies, forces);
        updateBodies(bodies, forces);
        printPositions(bodies);
        usleep(500000); // Pause for half a second
    }

    return 0;
}

void calculateForces(CelestialBody bodies[], double forces[][2]) {
    // Initialize forces to zero
    for (int i = 0; i < NUM_BODIES; ++i) {
        forces[i][0] = 0.0;
        forces[i][1] = 0.0;
    }

    // Calculate gravitational forces between bodies
    for (int i = 0; i < NUM_BODIES; ++i) {
        for (int j = 0; j < NUM_BODIES; ++j) {
            if (i != j) {
                double dx = bodies[j].posX - bodies[i].posX;
                double dy = bodies[j].posY - bodies[i].posY;
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                forces[i][0] += force * (dx / distance); // Force in X direction
                forces[i][1] += force * (dy / distance); // Force in Y direction
            }
        }
    }
}

void updateBodies(CelestialBody bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; ++i) {
        // Update velocities based on forces (F = m * a -> a = F/m)
        bodies[i].velX += (forces[i][0] / bodies[i].mass) * TIME_STEP;
        bodies[i].velY += (forces[i][1] / bodies[i].mass) * TIME_STEP;

        // Update positions based on velocities
        bodies[i].posX += bodies[i].velX * TIME_STEP;
        bodies[i].posY += bodies[i].velY * TIME_STEP;
    }
}

void printPositions(const CelestialBody bodies[]) {
    printf("Current positions of celestial bodies:\n");
    for (int i = 0; i < NUM_BODIES; ++i) {
        printf("%s: (%.2f, %.2f)\n", bodies[i].name, bodies[i].posX, bodies[i].posY);
    }
    printf("\n");
}