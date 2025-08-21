//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 5
#define GRAVITY_CONSTANT 9.81
#define TIME_STEP 1.0
#define MAX_RESPAWN 10000

typedef struct {
    char name[20];
    float mass; // in kg
    float radius; // in meters
    float position[3]; // x, y, z coordinates
    float velocity[3]; // x, y, z components
} Planet;

void initialize_planet(Planet *planet, const char *name, float mass, float radius, float x, float y, float z) {
    strncpy(planet->name, name, 20);
    planet->mass = mass;
    planet->radius = radius;
    planet->position[0] = x;
    planet->position[1] = y;
    planet->position[2] = z;
    planet->velocity[0] = 0;
    planet->velocity[1] = 0;
    planet->velocity[2] = 0;
}

void print_planet_info(Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Mass: %.2f kg\n", planet->mass);
    printf("Radius: %.2f m\n", planet->radius);
    printf("Position: (%.2f, %.2f, %.2f)\n", planet->position[0], planet->position[1], planet->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n\n", planet->velocity[0], planet->velocity[1], planet->velocity[2]);
}

void update_planet(Planet *planet) {
    for (int i = 0; i < 3; i++) {
        planet->velocity[i] += (GRAVITY_CONSTANT * planet->mass) / (planet->radius * planet->radius) * TIME_STEP;
        planet->position[i] += planet->velocity[i] * TIME_STEP;

        // Check if the planet has gone out of bounds
        if (fabs(planet->position[i]) > MAX_RESPAWN) {
            planet->position[i] = 0; // reset position
        }
    }
}

void simulate_gravity(Planet planets[NUM_PLANETS], int total_steps) {
    for (int step = 0; step < total_steps; step++) {
        printf("Step %d:\n", step);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_planet(&planets[i]);
            print_planet_info(&planets[i]);
        }
        printf("-----------\n");
        sleep(1); // to simulate time passage
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    
    initialize_planet(&planets[0], "Terraformer", 7.5e24, 6371000, 0, 0, 0);
    initialize_planet(&planets[1], "Wasteland", 1.0e24, 3000000, 1e7, 2e7, 3e7);
    initialize_planet(&planets[2], "Ruins", 3.0e23, 2000000, -1e7, -1e7, 2e7);
    initialize_planet(&planets[3], "Reclaimer", 5.0e24, 5500000, 3e7, 0, -1e7);
    initialize_planet(&planets[4], "Vortex", 8.5e24, 7000000, 2e7, -3e7, 1e7);

    printf("Welcome to the Post-Apocalyptic Gravity Simulator!\n");
    printf("As the remnants of civilization, we observe the collision and dance of planets.\n");
    sleep(2);
    
    int steps = 10; // define the number of simulation steps
    simulate_gravity(planets, steps);

    printf("Simulation ended. The cosmos continues to ebb and flow amidst the ruins of existence.\n");
    
    return 0;
}