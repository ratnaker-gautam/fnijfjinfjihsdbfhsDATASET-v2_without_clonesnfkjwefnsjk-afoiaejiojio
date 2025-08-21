//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: inquisitive
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.1 // Time interval for simulation
#define SPACE_SIZE 100 // Size of the space for simulation

typedef struct {
    double mass; // Mass of the planet
    double x;    // X-coordinate in 2D space
    double y;    // Y-coordinate in 2D space
} Planet;

typedef struct {
    double x;    // X-coordinate in 2D space
    double y;    // Y-coordinate in 2D space
    double vx;   // Velocity in X-direction
    double vy;   // Velocity in Y-direction
    double mass; // Mass of the object
} SpaceObject;

void printSpace(SpaceObject obj, Planet planets[], int numPlanets) {
    system("clear"); // Clear the console screen for better visualization
    printf("Object Position: (%.2f, %.2f)\n", obj.x, obj.y);
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: Mass = %.2e, Position = (%.2f, %.2f)\n", i + 1, planets[i].mass, planets[i].x, planets[i].y);
    }
}

void updatePosition(SpaceObject *obj, Planet planets[], int numPlanets) {
    double fx = 0.0, fy = 0.0;

    // Calculate gravitational force from each planet
    for (int i = 0; i < numPlanets; i++) {
        double dx = planets[i].x - obj->x;
        double dy = planets[i].y - obj->y;
        double distance = sqrt(dx * dx + dy * dy);
        
        if (distance > 0) {
            double force = (G * planets[i].mass * obj->mass) / (distance * distance);
            fx += force * dx / distance; // Force component in x-direction
            fy += force * dy / distance; // Force component in y-direction
        }
    }

    // Update velocities based on the gravitational force
    obj->vx += (fx / obj->mass) * TIME_STEP;
    obj->vy += (fy / obj->mass) * TIME_STEP;

    // Update position based on the velocity
    obj->x += obj->vx * TIME_STEP;
    obj->y += obj->vy * TIME_STEP;

    // Boundary checking
    if (obj->x < -SPACE_SIZE)
        obj->x = -SPACE_SIZE;
    if (obj->x > SPACE_SIZE)
        obj->x = SPACE_SIZE;
    if (obj->y < -SPACE_SIZE)
        obj->y = -SPACE_SIZE;
    if (obj->y > SPACE_SIZE)
        obj->y = SPACE_SIZE;
}

int main() {
    // Initialize planets
    Planet planets[2];
    planets[0].mass = 5.972e24; // Mass of Earth
    planets[0].x = -30; // X position of Earth
    planets[0].y = 0;   // Y position of Earth

    planets[1].mass = 7.348e22; // Mass of Moon
    planets[1].x = -10; // X position of Moon
    planets[1].y = 20;  // Y position of Moon

    // Initialize space object (a hypothetical satellite)
    SpaceObject satellite;
    satellite.x = 0;  // Starting position in the middle of the sandbox
    satellite.y = 0;
    satellite.vx = 0;  // Starting with zero velocity
    satellite.vy = 0;
    satellite.mass = 1000; // Mass of the satellite

    // Simulation loop
    for (int step = 0; step < 100; step++) {
        printSpace(satellite, planets, 2);
        updatePosition(&satellite, planets, 2);
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}