//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: protected
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Simulation time step
#define TOTAL_TIME 10.0 // Total simulation time

typedef struct {
    char name[50];
    double mass; // Mass in kg
    double x; // X position in meters
    double y; // Y position in meters
    double vx; // Velocity in X direction in m/s
    double vy; // Velocity in Y direction in m/s
} Planet;

void initializePlanet(Planet* planet, const char* name, double mass, double x, double y, double vx, double vy) {
    strcpy(planet->name, name);
    planet->mass = mass;
    planet->x = x;
    planet->y = y;
    planet->vx = vx;
    planet->vy = vy;
}

void computeGravitationalForce(Planet* p1, Planet* p2, double* fx, double* fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) {
        *fx = 0;
        *fy = 0;
        return;
    }
    
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    *fx = force * (dx / distance);
    *fy = force * (dy / distance);
}

void updatePlanet(Planet* planet, double fx, double fy) {
    // Update velocity
    planet->vx += fx / planet->mass * TIME_STEP;
    planet->vy += fy / planet->mass * TIME_STEP;

    // Update position
    planet->x += planet->vx * TIME_STEP;
    planet->y += planet->vy * TIME_STEP;
}

void printPlanetState(const Planet* planet, double time) {
    printf("Time: %.2f s, %s - Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
           time, planet->name, planet->x, planet->y, planet->vx, planet->vy);
}

int main() {
    Planet earth, moon;
    initializePlanet(&earth, "Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0);
    initializePlanet(&moon, "Moon", 7.347673e22, 384400000.0, 0.0, 0.0, 1022.0); // approximately 1022 m/s tangential speed

    double time = 0.0;
    
    printf("Gravitational Simulation of Earth and Moon:\n");
    printf("--------------------------------------------------\n");

    for (int i = 0; time < TOTAL_TIME; ++i) {
        double fx, fy;
        computeGravitationalForce(&earth, &moon, &fx, &fy);
        updatePlanet(&moon, fx, fy);
        printPlanetState(&moon, time);

        // Update Earth's position and velocity conservatively (not affected by Moon)
        printPlanetState(&earth, time);

        time += TIME_STEP;
    }

    return 0;
}