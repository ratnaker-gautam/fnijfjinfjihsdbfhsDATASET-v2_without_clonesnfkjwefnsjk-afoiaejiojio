//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define MAX_PLANETS 10  // Maximum number of planets
#define SIMULATION_TIME 30 // Simulation time in seconds
#define DELTA_T 0.01 // Time step for simulation

typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // velocity in m/s
} Planet;

Planet planets[MAX_PLANETS];
int num_planets = 0;

void add_planet(char* name, double mass, double x, double y, double z) {
    if (num_planets >= MAX_PLANETS) {
        fprintf(stderr, "Too many planets! Max allowed is %d.\n", MAX_PLANETS);
        exit(EXIT_FAILURE);
    }
    Planet *p = &planets[num_planets++];
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->mass = mass;
    p->position[0] = x;
    p->position[1] = y;
    p->position[2] = z;
    p->velocity[0] = p->velocity[1] = p->velocity[2] = 0.0;
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double r[3];
    for (int i = 0; i < 3; i++) {
        r[i] = p2->position[i] - p1->position[i];
    }
    double distance_squared = r[0]*r[0] + r[1]*r[1] + r[2]*r[2];
    if (distance_squared == 0) return 0.0; // Avoid division by zero
    double force_magnitude = G * p1->mass * p2->mass / distance_squared;
    return force_magnitude;
}

void update_velocities() {
    for (int i = 0; i < num_planets; i++) {
        double net_force[3] = {0.0, 0.0, 0.0};
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double force = calculate_gravitational_force(&planets[i], &planets[j]);
                for (int k = 0; k < 3; k++) {
                    net_force[k] += force * (planets[j].position[k] - planets[i].position[k]) / planets[i].mass;
                }
            }
        }
        for (int k = 0; k < 3; k++) {
            planets[i].velocity[k] += net_force[k] * DELTA_T;
        }
    }
}

void update_positions() {
    for (int i = 0; i < num_planets; i++) {
        for (int k = 0; k < 3; k++) {
            planets[i].position[k] += planets[i].velocity[k] * DELTA_T;
        }
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        Planet *p = &planets[i];
        printf("Planet %s | Mass: %.2e kg | Position: (%.2f, %.2f, %.2f) | Velocity: (%.2f, %.2f, %.2f)\n",
                p->name, p->mass, p->position[0], p->position[1], p->position[2], p->velocity[0], p->velocity[1], p->velocity[2]);
    }
}

int main() {
    // Add planets
    srand(time(NULL)); // Seed for randomness
    add_planet("Earth", 5.972e24, 0, 0, 0);
    add_planet("Mars", 6.417e23, 227.9e9, 0, 0);
    add_planet("Venus", 4.867e24, 0, 108.2e9, 0);
    
    // Space is cold, and conspiracies are everywhere.
    for (double t = 0.0; t < SIMULATION_TIME; t += DELTA_T) {
        printf("Time: %.2f seconds\n", t);
        update_velocities();
        update_positions();
        print_planets();
        printf("===================================\n");
    }

    return 0;
}