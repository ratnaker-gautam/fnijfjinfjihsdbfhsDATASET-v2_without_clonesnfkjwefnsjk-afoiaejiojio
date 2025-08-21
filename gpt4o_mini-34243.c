//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets in the simulation
#define TIME_STEP 3600 // Simulating each step as one hour
#define SIM_DURATION 86400 // Total simulation duration in seconds (1 day)

typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // x, y, z positions
    double velocity[3]; // vx, vy, vz velocities
} Planet;

void initialize_planets(Planet *planets) {
    // Initializing planet data, names, masses, positions and velocities
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24;
    planets[0].position[0] = 1.496e11; // 1 AU in meters
    planets[0].position[1] = 0;
    planets[0].position[2] = 0;
    planets[0].velocity[0] = 0;
    planets[0].velocity[1] = 29780; // Orbital velocity in m/s
    planets[0].velocity[2] = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Mars");
    planets[1].mass = 0.64171e24;
    planets[1].position[0] = 2.279e11;
    planets[1].position[1] = 0;
    planets[1].position[2] = 0;
    planets[1].velocity[0] = 0;
    planets[1].velocity[1] = 24077; // Orbital velocity in m/s
    planets[1].velocity[2] = 0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Venus");
    planets[2].mass = 4.8675e24;
    planets[2].position[0] = 1.082e11;
    planets[2].position[1] = 0;
    planets[2].position[2] = 0;
    planets[2].velocity[0] = 0;
    planets[2].velocity[1] = 35020; // Orbital velocity in m/s
    planets[2].velocity[2] = 0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Jupiter");
    planets[3].mass = 1.898e27;
    planets[3].position[0] = 7.785e11;
    planets[3].position[1] = 0;
    planets[3].position[2] = 0;
    planets[3].velocity[0] = 0;
    planets[3].velocity[1] = 13070; // Orbital velocity in m/s
    planets[3].velocity[2] = 0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Saturn");
    planets[4].mass = 5.683e26;
    planets[4].position[0] = 1.429e12;
    planets[4].position[1] = 0;
    planets[4].position[2] = 0;
    planets[4].velocity[0] = 0;
    planets[4].velocity[1] = 9640; // Orbital velocity in m/s
    planets[4].velocity[2] = 0;
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance < 1e-10) return 0; // Avoid division by zero

    return (G * p1->mass * p2->mass) / (distance * distance);
}

void update_velocities_and_positions(Planet *planets, double dt) {
    double forces[NUM_PLANETS][3] = {0}; // Store accumulated forces for each planet

    for (int i = 0; i < NUM_PLANETS; ++i) {
        for (int j = 0; j < NUM_PLANETS; ++j) {
            if (i != j) {
                double force = calculate_gravitational_force(&planets[i], &planets[j]);
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                
                forces[i][0] += force * (dx / distance);
                forces[i][1] += force * (dy / distance);
                forces[i][2] += force * (dz / distance);
            }
        }
    }

    for (int i = 0; i < NUM_PLANETS; ++i) {
        for (int j = 0; j < 3; ++j) {
            double acceleration = forces[i][j] / planets[i].mass;
            planets[i].velocity[j] += acceleration * dt;
            planets[i].position[j] += planets[i].velocity[j] * dt;
        }
    }
}

void print_planet_data(Planet *planets) {
    printf("Planet Data:\n");
    for (int i = 0; i < NUM_PLANETS; ++i) {
        printf("%s: Position(%e, %e, %e), Velocity(%e, %e, %e)\n",
               planets[i].name, 
               planets[i].position[0], 
               planets[i].position[1], 
               planets[i].position[2], 
               planets[i].velocity[0], 
               planets[i].velocity[1], 
               planets[i].velocity[2]);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    printf("Starting Simulation...\n");
    for (double t = 0; t < SIM_DURATION; t += TIME_STEP) {
        print_planet_data(planets);
        update_velocities_and_positions(planets, TIME_STEP);
    }
    
    printf("Simulation Complete!\n");
    return 0;
}