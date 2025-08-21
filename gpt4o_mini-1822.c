//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time increment for simulation

typedef struct {
    double mass;
    double position[3]; // x, y, z position
    double velocity[3]; // x, y, z velocity
} Planet;

void initialize_planet(Planet *p, double mass, double x, double y, double z, double vx, double vy, double vz) {
    p->mass = mass;
    p->position[0] = x;
    p->position[1] = y;
    p->position[2] = z;
    p->velocity[0] = vx;
    p->velocity[1] = vy;
    p->velocity[2] = vz;
}

void calculate_gravity(Planet *p1, Planet *p2) {
    double distance[3], force_mag, force[3];
    
    // Calculate the distance vector
    for (int i = 0; i < 3; i++) {
        distance[i] = p2->position[i] - p1->position[i];
    }
    
    double dist_squared = distance[0] * distance[0] + distance[1] * distance[1] + distance[2] * distance[2];
    force_mag = (G * p1->mass * p2->mass) / dist_squared;
    
    // Calculate the force vector
    for (int i = 0; i < 3; i++) {
        force[i] = (distance[i] / sqrt(dist_squared)) * force_mag;
    }

    // Update velocities based on force
    for (int i = 0; i < 3; i++) {
        p1->velocity[i] += force[i] / p1->mass * TIME_STEP;
        p2->velocity[i] -= force[i] / p2->mass * TIME_STEP; // Equal and opposite reaction
    }
}

void update_position(Planet *p) {
    for (int i = 0; i < 3; i++) {
        p->position[i] += p->velocity[i] * TIME_STEP;
    }
}

void print_planet_info(const Planet *p, const char *name) {
    printf("%s - Position: (%.2f, %.2f, %.2f) | Velocity: (%.2f, %.2f, %.2f)\n", 
           name, p->position[0], p->position[1], p->position[2], 
           p->velocity[0], p->velocity[1], p->velocity[2]);
}

int main() {
    Planet earth, moon;
    
    initialize_planet(&earth, 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    initialize_planet(&moon, 7.342e22, 3.844e8, 0.0, 0.0, 0.0, 1.022e3, 0.0);
    
    printf("Starting Gravity Simulation...\n");
    for (int step = 0; step < 1000; step++) {
        print_planet_info(&earth, "Earth");
        print_planet_info(&moon, "Moon");
        printf("\n");
        
        calculate_gravity(&earth, &moon);
        
        update_position(&earth);
        update_position(&moon);
    }

    printf("Simulation finished!\n");
    return 0;
}