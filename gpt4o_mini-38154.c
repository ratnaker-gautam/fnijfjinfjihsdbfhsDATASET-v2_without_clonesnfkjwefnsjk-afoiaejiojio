//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant in m^3 kg^-1 s^-2
#define SIMULATION_STEPS 1000
#define TIME_STEP 3600 // seconds, e.g., one hour
#define PLANET_COUNT 3  // Number of planets in the simulation

typedef struct {
    char name[20];
    double mass;      // in kg
    double position[2]; // x and y positions in meters
    double velocity[2]; // vx and vy in m/s
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize planets with their properties
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24; // in kg
    planets[0].position[0] = 0; // x position
    planets[0].position[1] = 0; // y position
    planets[0].velocity[0] = 0; // vx
    planets[0].velocity[1] = 0; // vy

    snprintf(planets[1].name, sizeof(planets[1].name), "Moon");
    planets[1].mass = 7.348e22; // in kg
    planets[1].position[0] = 3.844e8; // 384400 km in meters
    planets[1].position[1] = 0; // y position
    planets[1].velocity[0] = 0; // vx
    planets[1].velocity[1] = 1022; // vy in m/s for circular orbit

    snprintf(planets[2].name, sizeof(planets[2].name), "Mars");
    planets[2].mass = 6.4171e23; // in kg
    planets[2].position[0] = 2.279e11; // Mars distance from the Sun
    planets[2].position[1] = 0; // y position
    planets[2].velocity[0] = 0; // vx
    planets[2].velocity[1] = 24130; // vy in m/s for orbit
}

void compute_gravitational_acceleration(Planet *p, Planet planets[]) {
    double ax = 0.0, ay = 0.0;
    
    for (int i = 0; i < PLANET_COUNT; i++) {
        if (strcmp(p->name, planets[i].name) == 0) continue;

        double dx = planets[i].position[0] - p->position[0];
        double dy = planets[i].position[1] - p->position[1];
        double distance = sqrt(dx * dx + dy * dy);
        
        if (distance > 0) {
            double force = G * (p->mass * planets[i].mass) / (distance * distance);
            ax += force * (dx / distance) / p->mass;
            ay += force * (dy / distance) / p->mass;
        }
    }

    p->velocity[0] += ax * TIME_STEP;
    p->velocity[1] += ay * TIME_STEP;
}

void update_planets(Planet planets[]) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
    }
}

void print_planet_positions(Planet planets[]) {
    printf("Current positions of planets:\n");
    for (int i = 0; i < PLANET_COUNT; i++) {
        printf("%s: (%e, %e)\n", planets[i].name, planets[i].position[0], planets[i].position[1]);
    }
    printf("\n");
}

int main() {
    Planet planets[PLANET_COUNT];

    initialize_planets(planets);
    
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        for (int i = 0; i < PLANET_COUNT; i++) {
            compute_gravitational_acceleration(&planets[i], planets);
        }
        
        update_planets(planets);
        print_planet_positions(planets);
        
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}