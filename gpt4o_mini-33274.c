//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets to simulate
#define TIME_STEP 1.0 // Time step for simulation in seconds

typedef struct {
    char name[20];
    double mass; // in kilograms
    double posX; // current X position
    double posY; // current Y position
    double velX; // velocity in X direction
    double velY; // velocity in Y direction
} Planet;

void initPlanets(Planet planets[NUM_PLANETS]) {
    // Initializing planets with random positions and velocities
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet %d", i + 1);
        planets[i].mass = (1 + rand() % 10) * 1e24; // Mass between 1e24 and 10e24 kg
        planets[i].posX = (rand() % 2000) - 1000; // Random X position between -1000 and +1000
        planets[i].posY = (rand() % 2000) - 1000; // Random Y position between -1000 and +1000
        planets[i].velX = (rand() % 100) * 1e3; // Random initial velocity
        planets[i].velY = (rand() % 100) * 1e3; // Random initial velocity
    }
}

void printPlanetInfo(Planet planet) {
    printf("✨ %s: Mass: %.2e kg | Position: (%.2f, %.2f) m | Velocity: (%.2f, %.2f) m/s ✨\n",
           planet.name, planet.mass, planet.posX, planet.posY, planet.velX, planet.velY);
}

void updatePosition(Planet *planet) {
    planet->posX += planet->velX * TIME_STEP;
    planet->posY += planet->velY * TIME_STEP;
}

void calculateGravitationalForces(Planet planets[NUM_PLANETS]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double totalForceX = 0, totalForceY = 0;
        
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i == j) continue; // Skip self-interaction
            double dx = planets[j].posX - planets[i].posX;
            double dy = planets[j].posY - planets[i].posY;
            double distance = sqrt(dx * dx + dy * dy);
            double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
            totalForceX += force * (dx / distance);
            totalForceY += force * (dy / distance);
        }

        // Update velocities based on total forces
        planets[i].velX += (totalForceX / planets[i].mass) * TIME_STEP;
        planets[i].velY += (totalForceY / planets[i].mass) * TIME_STEP;
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    printf("🌌 Welcome to the Planet Gravity Simulation! 🌌\n");

    initPlanets(planets);
    
    printf("Initial state of planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printPlanetInfo(planets[i]);
    }

    for (int t = 0; t < 100; t++) {  // Simulate for 100 time steps
        // Update gravitational forces and positions
        calculateGravitationalForces(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePosition(&planets[i]);
        }

        // Show the state of planets after this time step
        printf("\nState of planets after %d seconds:\n", (t + 1) * TIME_STEP);
        for (int i = 0; i < NUM_PLANETS; i++) {
            printPlanetInfo(planets[i]);
        }
    }
    
    printf("🌠 Simulation complete! Thanks for exploring the cosmos with us! 🌠\n");
    return 0;
}