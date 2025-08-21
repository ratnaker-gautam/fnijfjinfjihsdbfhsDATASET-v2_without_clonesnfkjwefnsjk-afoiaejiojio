//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 1    // Time step for simulation
#define NUM_PLANETS 5 // Number of planets in the simulation

typedef struct {
    double mass;     // Mass of the planet
    double pos[2];   // Position of the planet (x, y)
    double vel[2];   // Velocity of the planet (vx, vy)
} Planet;

void update_position(Planet *planet) {
    // Update the position based on current velocity
    planet->pos[0] += planet->vel[0] * TIMESTEP;
    planet->pos[1] += planet->vel[1] * TIMESTEP;
}

void calculate_force(Planet *planets, int index, double *force) {
    // Recursively calculate the gravitational force on the index planet
    if (index >= NUM_PLANETS) return;

    double dx = planets[index].pos[0] - planets[0].pos[0];
    double dy = planets[index].pos[1] - planets[0].pos[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) {
        // Avoid division by zero
        calculate_force(planets, index + 1, force);
        return;
    }

    double F = (G * planets[0].mass * planets[index].mass) / (distance * distance);
    
    force[0] += (F * dx / distance);
    force[1] += (F * dy / distance);

    calculate_force(planets, index + 1, force);
}

void update_velocity(Planet *planets, int index) {
    // Recursively update the velocity of the planet
    if (index >= NUM_PLANETS) return;

    double force[2] = {0.0, 0.0};
    
    calculate_force(planets, index, force);
    
    planets[index].vel[0] += (force[0] / planets[index].mass) * TIMESTEP;
    planets[index].vel[1] += (force[1] / planets[index].mass) * TIMESTEP;

    update_velocity(planets, index + 1);
}

void simulate(Planet *planets, int time_steps) {
    // Main recursion for the simulation
    if (time_steps <= 0) return;

    // Update velocities and positions for each planet
    update_velocity(planets, 0);
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        update_position(&planets[i]);
        printf("Planet %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n", 
               i, planets[i].pos[0], planets[i].pos[1], planets[i].vel[0], planets[i].vel[1]);
    }
    printf("\n");
    
    simulate(planets, time_steps - 1);
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {5.972e24, {0.0, 0.0}, {0.0, 0.0}}, // Earth
        {7.348e22, {384400000.0, 0.0}, {0.0, 1022.0}}, // Moon
        {6.4171e23, {227940000000.0, 0.0}, {0.0, 24077.0}}, // Mars
        {1.989e30, {0.0, 149600000000.0}, {0.0, 29783.0}}, // Sun
        {1.898e27, {778500000000.0, 0.0}, {0.0, 13070.0}}  // Jupiter
    };

    int simulation_steps = 10; // Number of simulation steps
    simulate(planets, simulation_steps);

    return 0;
}