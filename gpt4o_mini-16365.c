//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 1000 // Time step in milliseconds
#define NUM_PLANETS 3

typedef struct {
    double mass;
    double pos[2];    // x, y position
    double vel[2];    // x, y velocity
} Planet;

void update_position(Planet *p, double dt) {
    p->pos[0] += p->vel[0] * dt;
    p->pos[1] += p->vel[1] * dt;
}

void compute_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double dx = p2->pos[0] - p1->pos[0];
    double dy = p2->pos[1] - p1->pos[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Avoid division by zero
    
    double F = (G * p1->mass * p2->mass) / (distance * distance);
    force[0] += F * (dx / distance);
    force[1] += F * (dy / distance);
}

void update_motion(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double force[2] = {0.0, 0.0};
        
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                compute_gravitational_force(&planets[i], &planets[j], force);
            }
        }
        
        // Update velocity based on the net force
        planets[i].vel[0] += (force[0] / planets[i].mass) * (TIMESTEP / 1000.0); // Convert ms to seconds
        planets[i].vel[1] += (force[1] / planets[i].mass) * (TIMESTEP / 1000.0);
        
        // Update position
        update_position(&planets[i], TIMESTEP / 1000.0);
    }
}

void print_planets(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
               i, planets[i].pos[0], planets[i].pos[1], 
               planets[i].vel[0], planets[i].vel[1]);
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {5.972e24, {0.0, 0.0}, {0.0, 0.0}}, // Earth
        {1.989e30, {1.496e11, 0.0}, {0.0, 29780.0}}, // Sun
        {7.348e22, {3.844e8, 0.0}, {0.0, 1022.0}}  // Moon
    };
    
    while (1) {
        printf("\033[H\033[J"); // Clear the terminal screen
        print_planets(planets);
        update_motion(planets);
        usleep(TIMESTEP * 1000); // Sleep to simulate time passing
    }
    
    return 0;
}