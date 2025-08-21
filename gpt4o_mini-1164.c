//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY_CONSTANT 6.67430e-11
#define TIME_STEP 1.0
#define PI 3.14159265358979323846
#define NUM_PLANETS 3

typedef struct {
    double mass; // in kg
    double position[2]; // x, y position
    double velocity[2]; // vx, vy velocity
} Planet;

void update_velocity(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        double force[2] = {0.0, 0.0};
        
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double distance = sqrt(dx * dx + dy * dy);
                
                if (distance < 1e-10) continue; // Avoid division by zero
                
                double gravitational_force = (GRAVITY_CONSTANT * planets[i].mass * planets[j].mass) / (distance * distance);
                force[0] += gravitational_force * (dx / distance);
                force[1] += gravitational_force * (dy / distance);
            }
        }
        
        planets[i].velocity[0] += force[0] / planets[i].mass * TIME_STEP;
        planets[i].velocity[1] += force[1] / planets[i].mass * TIME_STEP;
    }
}

void update_position(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
    }
}

void print_planets(const Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n", 
                i, planets[i].position[0], planets[i].position[1],
                planets[i].velocity[0], planets[i].velocity[1]);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {5.972e24, {0.0, 0.0}, {0.0, 0.0}},  // Earth-like planet
        {7.348e22, {384400000.0, 0.0}, {0.0, 1022.0}}, // Moon-like planet
        {6.423e23, {227940000000.0, 0.0}, {0.0, 24000.0}} // Mars-like planet
    };

    int iterations = 100;

    for (int step = 0; step < iterations; step++) {
        printf("Iteration %d:\n", step);
        
        update_velocity(planets, NUM_PLANETS);
        update_position(planets, NUM_PLANETS);
        print_planets(planets, NUM_PLANETS);
        
        usleep(100000); // Sleep for a short period to visualize
    }

    return 0;
}