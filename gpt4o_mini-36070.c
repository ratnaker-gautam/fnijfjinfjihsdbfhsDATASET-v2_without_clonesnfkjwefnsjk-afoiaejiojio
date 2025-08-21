//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265
#define TIME_INCREMENT 3600 // 1 hour in seconds
#define NUM_PLANETS 5

// Structure for a celestial body
typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in meters
    double position[3]; // x, y, z positions
    double velocity[3]; // velocity in x, y, z
} CelestialBody;

// Function prototypes
void initializeBodies(CelestialBody bodies[], int num_bodies);
void updatePositions(CelestialBody bodies[], int num_bodies);
void calculateGravitationalForces(CelestialBody bodies[], int num_bodies);

int main() {
    srand(time(NULL));
    CelestialBody bodies[NUM_PLANETS];
    
    initializeBodies(bodies, NUM_PLANETS);

    for (int t = 0; t < 24; t++) { // Simulate for 24 hours
        printf("Time: %d hours\n", t);
        calculateGravitationalForces(bodies, NUM_PLANETS);
        updatePositions(bodies, NUM_PLANETS);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            printf("%s -> Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
                bodies[i].name, bodies[i].position[0], bodies[i].position[1], bodies[i].position[2],
                bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
        }
        printf("\n");
    }

    return 0;
}

// Initialize celestial bodies with random properties
void initializeBodies(CelestialBody bodies[], int num_bodies) {
    const char* names[] = {"PlanetA", "PlanetB", "PlanetC", "PlanetD", "PlanetE"};
    
    for (int i = 0; i < num_bodies; i++) {
        snprintf(bodies[i].name, sizeof(bodies[i].name), "%s", names[i]);
        
        bodies[i].mass = (rand() % 1000 + 1) * 1e24; // Random mass in (1e24 to 1e27 kg)
        bodies[i].radius = (rand() % 100 + 1) * 1e6; // Random radius in (1e6 to 1e8 m)
        
        // Random initial position within a 1 billion km range
        bodies[i].position[0] = (rand() % 2000000000) - 1000000000;
        bodies[i].position[1] = (rand() % 2000000000) - 1000000000;
        bodies[i].position[2] = (rand() % 2000000000) - 1000000000;
        
        // Random initial velocity
        bodies[i].velocity[0] = (rand() % 50000) - 25000; // Random velocity in x
        bodies[i].velocity[1] = (rand() % 50000) - 25000; // Random velocity in y
        bodies[i].velocity[2] = (rand() % 50000) - 25000; // Random velocity in z
    }
}

// Calculate gravitational forces between planets
void calculateGravitationalForces(CelestialBody bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = 0; j < num_bodies; j++) {
            if (i != j) {
                double dx = bodies[j].position[0] - bodies[i].position[0];
                double dy = bodies[j].position[1] - bodies[i].position[1];
                double dz = bodies[j].position[2] - bodies[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                
                // Calculate gravitational force
                double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);
                double ax = force / bodies[i].mass * (dx / distance);
                double ay = force / bodies[i].mass * (dy / distance);
                double az = force / bodies[i].mass * (dz / distance);
                
                // Update velocity based on acceleration
                bodies[i].velocity[0] += ax * TIME_INCREMENT;
                bodies[i].velocity[1] += ay * TIME_INCREMENT;
                bodies[i].velocity[2] += az * TIME_INCREMENT;
            }
        }
    }
}

// Update the positions of the celestial bodies based on their velocity
void updatePositions(CelestialBody bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].position[0] += bodies[i].velocity[0] * TIME_INCREMENT;
        bodies[i].position[1] += bodies[i].velocity[1] * TIME_INCREMENT;
        bodies[i].position[2] += bodies[i].velocity[2] * TIME_INCREMENT;
    }
}