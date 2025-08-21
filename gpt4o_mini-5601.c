//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11  // Gravitational constant
#define MAX_PLANETS 10 // Maximum number of planets
#define TIME_STEP 3600 // Time step in seconds (1 hour)

typedef struct {
    char name[30];
    double mass; // in kg
    double position[3]; // x, y, z in meters
    double velocity[3]; // vx, vy, vz in meters per second
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_gravitational_force(Planet *planet1, Planet *planet2, double *force) {
    double dx = planet2->position[0] - planet1->position[0];
    double dy = planet2->position[1] - planet1->position[1];
    double dz = planet2->position[2] - planet1->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);

    if (distance == 0) {
        force[0] = force[1] = force[2] = 0;
        return; // Prevent division by zero
    }

    double f = (G * planet1->mass * planet2->mass) / (distance * distance);
    force[0] = f * (dx / distance);
    force[1] = f * (dy / distance);
    force[2] = f * (dz / distance);
}

// Function to update the planet positions based on their velocities and applied forces
void update_planets(Planet *planets, int planet_count) {
    for (int i = 0; i < planet_count; i++) {
        // Calculate net forces on planet[i]
        double net_force[3] = {0, 0, 0};
        for (int j = 0; j < planet_count; j++) {
            if (i != j) {
                double force[3] = {0, 0, 0};
                calculate_gravitational_force(&planets[i], &planets[j], force);
                net_force[0] += force[0];
                net_force[1] += force[1];
                net_force[2] += force[2];
            }
        }

        // Update velocities based on the net force
        double acceleration[3] = {net_force[0] / planets[i].mass, net_force[1] / planets[i].mass, net_force[2] / planets[i].mass};
        planets[i].velocity[0] += acceleration[0] * TIME_STEP;
        planets[i].velocity[1] += acceleration[1] * TIME_STEP;
        planets[i].velocity[2] += acceleration[2] * TIME_STEP;

        // Update positions based on the new velocities
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
        planets[i].position[2] += planets[i].velocity[2] * TIME_STEP;
    }
}

// Function to print the planets' data
void print_planets(Planet *planets, int planet_count) {
    printf("Current State of Planets:\n");
    for (int i = 0; i < planet_count; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf(" Mass: %.2e kg\n", planets[i].mass);
        printf(" Position: (%.2e, %.2e, %.2e)\n", planets[i].position[0], planets[i].position[1], planets[i].position[2]);
        printf(" Velocity: (%.2e, %.2e, %.2e)\n\n", planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    Planet solar_system[MAX_PLANETS];
    int planet_count = 0;

    // Initialize planets
    strcpy(solar_system[planet_count].name, "Earth");
    solar_system[planet_count].mass = 5.972e24; // kg
    solar_system[planet_count].position[0] = 1.496e11; // m (1 AU)
    solar_system[planet_count].position[1] = 0; 
    solar_system[planet_count].position[2] = 0; 
    solar_system[planet_count].velocity[0] = 0; 
    solar_system[planet_count].velocity[1] = 29780; // m/s
    solar_system[planet_count].velocity[2] = 0; 
    planet_count++;

    strcpy(solar_system[planet_count].name, "Mars");
    solar_system[planet_count].mass = 6.4171e23; // kg
    solar_system[planet_count].position[0] = 2.279e11; // m
    solar_system[planet_count].position[1] = 0; 
    solar_system[planet_count].position[2] = 0; 
    solar_system[planet_count].velocity[0] = 0; 
    solar_system[planet_count].velocity[1] = 24077; // m/s
    solar_system[planet_count].velocity[2] = 0; 
    planet_count++;

    while (1) {
        print_planets(solar_system, planet_count);
        update_planets(solar_system, planet_count);
        sleep(1); // Simulate passing of time and allow the output to be readable
        printf("\n=== Next Iteration ===\n");
    }
    
    return 0;
}