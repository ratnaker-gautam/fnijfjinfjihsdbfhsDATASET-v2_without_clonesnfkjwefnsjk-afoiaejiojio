//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265

typedef struct {
    char name[30];
    double mass;       // in kg
    double radius;     // in meters
    double position[3]; // x, y, z coordinates
    double velocity[3]; // vx, vy, vz velocities
} Planet;

void initializePlanet(Planet *p, const char *name, double mass, double radius, double x, double y, double z, double vx, double vy, double vz) {
    strncpy(p->name, name, sizeof(p->name) - 1);
    p->mass = mass;
    p->radius = radius;
    p->position[0] = x;
    p->position[1] = y;
    p->position[2] = z;
    p->velocity[0] = vx;
    p->velocity[1] = vy;
    p->velocity[2] = vz;
}

void computeGravity(Planet *p1, Planet *p2, double *force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance == 0) {
        force[0] = force[1] = force[2] = 0;
        return; // Prevent singularity
    }
    
    double F = (G * p1->mass * p2->mass) / (distance * distance);
    
    force[0] = F * (dx / distance);
    force[1] = F * (dy / distance);
    force[2] = F * (dz / distance);
}

void updatePlanet(Planet *p, double timeStep) {
    for (int i = 0; i < 3; i++) {
        p->position[i] += p->velocity[i] * timeStep;
    }
}

void displayPlanet(const Planet *p) {
    printf("Planet: %s\n", p->name);
    printf("Mass: %.2e kg\n", p->mass);
    printf("Radius: %.2f m\n", p->radius);
    printf("Position: (%.2f, %.2f, %.2f)\n", p->position[0], p->position[1], p->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n", p->velocity[0], p->velocity[1], p->velocity[2]);
    printf("---------------------------------------------------------\n");
}

void simulateGravityInteraction(Planet *p1, Planet *p2, double duration, double timeStep) {
    double force[3];
    double totalTime = 0.0;

    while (totalTime < duration) {
        computeGravity(p1, p2, force);

        // Update velocities due to gravitational force
        for (int i = 0; i < 3; i++) {
            p1->velocity[i] += (force[i] / p1->mass) * timeStep;
            p2->velocity[i] -= (force[i] / p2->mass) * timeStep; // equal and opposite reaction
        }

        // Update positions based on new velocities
        updatePlanet(p1, timeStep);
        updatePlanet(p2, timeStep);
        
        // Display current state of both planets
        displayPlanet(p1);
        displayPlanet(p2);
        
        totalTime += timeStep;
    }
}

int main() {
    Planet earth, moon;
    
    initializePlanet(&earth, "Earth", 5.972e24, 6371000, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    initializePlanet(&moon, "Moon", 7.342e22, 1737100, 384400000.0, 0.0, 0.0, 0.0, 0.0, 1022.0);
    
    printf("Initial State of the Solar System:\n");
    displayPlanet(&earth);
    displayPlanet(&moon);
    
    simulateGravityInteraction(&earth, &moon, 60 * 60 * 24, 60); // Simulate for one day with 1 minute time steps
    
    return 0;
}