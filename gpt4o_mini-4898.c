//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 0.01 // time step for the simulation
#define NUM_PLANETS 3 // number of planets in the simulation

typedef struct {
    double mass; // mass of the planet
    double x, y; // position of the planet
    double vx, vy; // velocity of the planet
} Planet;

void initializePlanets(Planet *planets) {
    // Initialize planets with mass and random positions and velocities
    planets[0].mass = 5.972e24; // Earth
    planets[0].x = 0.0; 
    planets[0].y = 0.0; 
    planets[0].vx = 0.0; 
    planets[0].vy = 0.0; 

    planets[1].mass = 6.4171e23; // Mars
    planets[1].x = 227.9e9; 
    planets[1].y = 0.0; 
    planets[1].vx = 0.0; 
    planets[1].vy = 24100; // orbital velocity in m/s

    planets[2].mass = 7.348e22; // Moon
    planets[2].x = 384.4e6; 
    planets[2].y = 0.0; 
    planets[2].vx = 0.0; 
    planets[2].vy = 1022; // orbital velocity in m/s
}

void updatePlanetPosition(Planet *planet) {
    // Update planet position based on its velocity
    planet->x += planet->vx * TIME_STEP;
    planet->y += planet->vy * TIME_STEP;
}

void calculateGravitationalForce(Planet *p1, Planet *p2, double *fx, double *fy) {
    /* Calculate the gravitational force exerted on planet p1 by planet p2 */
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    double force = (G * p1->mass * p2->mass) / (distance * distance);

    *fx += force * (dx / distance); // force in x direction
    *fy += force * (dy / distance); // force in y direction
}

void updatePlanetVelocity(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double fx = 0.0, fy = 0.0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                calculateGravitationalForce(&planets[i], &planets[j], &fx, &fy);
            }
        }
        planets[i].vx += (fx / planets[i].mass) * TIME_STEP;
        planets[i].vy += (fy / planets[i].mass) * TIME_STEP;
    }
}

void printPlanets(const Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position(%.2e, %.2e), Velocity(%.2e, %.2e)\n", 
                i + 1, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    for (int t = 0; t < 1000; t++) { // run the simulation for 1000 time steps
        updatePlanetVelocity(planets);
        updatePlanetPosition(planets);
        printPlanets(planets);
        usleep(100000); // sleep for a while to simulate time passing
    }
    
    return 0;
}