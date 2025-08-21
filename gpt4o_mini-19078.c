//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159

typedef struct {
    double mass;    // Mass of the planet
    double radius;  // Radius of the planet
    double x;       // X position
    double y;       // Y position
} Planet;

typedef struct {
    double x;       // X position of the object
    double y;       // Y position of the object
    double velocityX; // Velocity in X direction
    double velocityY; // Velocity in Y direction
    double mass;    // Mass of the object
} CelestialObject;

void simulateGravity(Planet *planet, CelestialObject *object, double timeStep) {
    double distanceX = object->x - planet->x;
    double distanceY = object->y - planet->y;
    double distance = sqrt(distanceX * distanceX + distanceY * distanceY);
    
    // Check if the object is within the gravitational influence of the planet
    if (distance <= planet->radius) {
        printf("Object has collided with the planet.\n");
        object->x = planet->x; // Place the object on the planet
        object->y = planet->y;
        object->velocityX = 0;
        object->velocityY = 0;
        return;
    }
    
    // Calculate gravitational force
    double force = (G * planet->mass * object->mass) / (distance * distance);
    
    // Calculate acceleration due to gravity
    double accelerationX = (force / object->mass) * (distanceX / distance);
    double accelerationY = (force / object->mass) * (distanceY / distance);
    
    // Update velocities
    object->velocityX += accelerationX * timeStep;
    object->velocityY += accelerationY * timeStep;

    // Update positions
    object->x += object->velocityX * timeStep;
    object->y += object->velocityY * timeStep;
}

void printState(const CelestialObject *object) {
    printf("Object Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
           object->x, object->y, object->velocityX, object->velocityY);
}

int main() {
    Planet earth = {5.972e24, 6371000, 0, 0}; // Mass and radius for Earth
    CelestialObject satellite = {7000000, 0, 1000, 7500, 1000}; // An example satellite

    double timeStep = 0.1; // 0.1 seconds
    double simulationDuration = 600; // Simulate for 600 seconds (10 minutes)
    int steps = (int)(simulationDuration / timeStep);
    
    printf("Starting simulation...\n");
    for (int i = 0; i < steps; i++) {
        simulateGravity(&earth, &satellite, timeStep);
        
        // Print state every 10 steps
        if (i % 10 == 0) {
            printState(&satellite);
        }
    }

    printf("Simulation ended.\n");
    return 0;
}