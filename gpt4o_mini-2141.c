//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define G 6.67430e-11  // Gravitational constant
#define MAX_PLANETS 10
#define TIME_STEP 60   // seconds

typedef struct {
    char name[20];
    double mass;       // in kg
    double position[3]; // x, y, z positions in meters
    double velocity[3]; // vx, vy, vz velocities in m/s
} Planet;

// Function prototypes
void initializePlanets(Planet planets[], int *count);
void updateGravity(Planet *planets, int count);
void updatePosition(Planet *planets, int count);
void displayPlanetInfo(Planet *planets, int count);

int main() {
    Planet planets[MAX_PLANETS];
    int count = 0;

    // Initialize planets
    initializePlanets(planets, &count);

    // Run the simulation for a number of time steps
    for (int step = 0; step < 10; step++) {
        printf("Time Step: %d\n", step);
        displayPlanetInfo(planets, count);
        updateGravity(planets, count);
        updatePosition(planets, count);
    }

    return 0;
}

void initializePlanets(Planet planets[], int *count) {
    // Example planets
    strcpy(planets[(*count)++].name, "Earth");
    planets[0].mass = 5.972e24;
    planets[0].position[0] = 0; 
    planets[0].position[1] = 0; 
    planets[0].position[2] = 0; 
    planets[0].velocity[0] = 0; 
    planets[0].velocity[1] = 30e3; 
    planets[0].velocity[2] = 0;

    strcpy(planets[(*count)++].name, "Moon");
    planets[1].mass = 7.348e22;
    planets[1].position[0] = 3.844e8; 
    planets[1].position[1] = 0; 
    planets[1].position[2] = 0; 
    planets[1].velocity[0] = 0; 
    planets[1].velocity[1] = 1022; 
    planets[1].velocity[2] = 0;
}

void updateGravity(Planet *planets, int count) {
    for (int i = 0; i < count; i++) {
        double force[3] = {0, 0, 0};
        
        for (int j = 0; j < count; j++) {
            if (i != j) {
                double r[3];
                r[0] = planets[j].position[0] - planets[i].position[0];
                r[1] = planets[j].position[1] - planets[i].position[1];
                r[2] = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(r[0]*r[0] + r[1]*r[1] + r[2]*r[2]);
                double gravitational_force = G * (planets[i].mass * planets[j].mass) / (distance * distance);

                // Normalize r to get the direction vector
                double force_direction[3] = {r[0] / distance, r[1] / distance, r[2] / distance};

                // Compute net force exerted on planet i
                force[0] += force_direction[0] * gravitational_force;
                force[1] += force_direction[1] * gravitational_force;
                force[2] += force_direction[2] * gravitational_force;
            }
        }

        // Update velocity based on the force applied
        planets[i].velocity[0] += (force[0] / planets[i].mass) * TIME_STEP;
        planets[i].velocity[1] += (force[1] / planets[i].mass) * TIME_STEP;
        planets[i].velocity[2] += (force[2] / planets[i].mass) * TIME_STEP;
    }
}

void updatePosition(Planet *planets, int count) {
    for (int i = 0; i < count; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
        planets[i].position[2] += planets[i].velocity[2] * TIME_STEP;
    }
}

void displayPlanetInfo(Planet *planets, int count) {
    for (int i = 0; i < count; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("  Mass: %.2e kg\n", planets[i].mass);
        printf("  Position: (%.2e, %.2e, %.2e) m\n", planets[i].position[0], planets[i].position[1], planets[i].position[2]);
        printf("  Velocity: (%.2e, %.2e, %.2e) m/s\n", planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}