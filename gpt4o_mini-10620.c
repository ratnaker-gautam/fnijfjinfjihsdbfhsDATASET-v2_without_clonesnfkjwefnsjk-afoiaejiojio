//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1   // Time increment in seconds
#define NUM_PLANETS 3 // Number of planets in the simulation
#define SIMULATION_TIME 60 // Total simulation time in seconds

typedef struct {
    char name[20];
    double mass; // Mass in kg
    double position[3]; // Position (x, y, z) in meters
    double velocity[3]; // Velocity (vx, vy, vz) in meters/second
} Planet;

// Function to calculate the force exerted by one planet on another
void calculate_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    double distance = sqrt(dx*dx + dy*dy + dz*dz);
    double magnitude = (G * p1->mass * p2->mass) / (distance * distance);
    
    force[0] = magnitude * (dx / distance);
    force[1] = magnitude * (dy / distance);
    force[2] = magnitude * (dz / distance);
}

// Function to update the position and velocity of a planet based on net forces
void update_planet(Planet *planet, double *net_force) {
    double acceleration[3] = { 
        net_force[0] / planet->mass, 
        net_force[1] / planet->mass,
        net_force[2] / planet->mass 
    };
    
    // Update velocity
    for (int i = 0; i < 3; i++) {
        planet->velocity[i] += acceleration[i] * TIME_STEP;
    }
    
    // Update position
    for (int i = 0; i < 3; i++) {
        planet->position[i] += planet->velocity[i] * TIME_STEP;
    }
}

// Function to print planet information
void print_planet_info(Planet *p) {
    printf("Planet: %s\n", p->name);
    printf("Mass: %.2e kg\n", p->mass);
    printf("Position: (%.2f, %.2f, %.2f)\n", p->position[0], p->position[1], p->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n\n", p->velocity[0], p->velocity[1], p->velocity[2]);
}

int main() {
    // Initialize planets
    Planet planets[NUM_PLANETS] = {
        { "Earth", 5.972e24, { 0.0, 0.0, 0.0 }, { 0.0, 0.0, 0.0 } },
        { "Mars", 6.417e23, { 227.9e9, 0.0, 0.0 }, { 0.0, 24100.0, 0.0 } },
        { "Venus", 4.867e24, { 108.2e9, 0.0, 0.0 }, { 0.0, 35000.0, 0.0 } }
    };
    
    double net_force[3];

    for (int t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            net_force[0] = net_force[1] = net_force[2] = 0.0; // Reset net force
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double force[3];
                    calculate_gravitational_force(&planets[i], &planets[j], force);
                    for (int k = 0; k < 3; k++) {
                        net_force[k] += force[k]; // Sum up all gravitational forces
                    }
                }
            }
            update_planet(&planets[i], net_force);
        }
        
        // Print current state of the planets
        printf("Time: %d seconds\n", t);
        for (int i = 0; i < NUM_PLANETS; i++) {
            print_planet_info(&planets[i]);
        }
        printf("---------------------------------------------------------\n");
    }

    return 0;
}