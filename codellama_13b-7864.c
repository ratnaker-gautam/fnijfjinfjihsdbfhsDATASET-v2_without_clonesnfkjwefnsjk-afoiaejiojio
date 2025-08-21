//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: immersive
/*
 * Planet Gravity Simulation
 *
 * A simple program that simulates the gravitational pull of a planet on a satellite
 *
 * Created by [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Struct for storing planet and satellite information
typedef struct {
    double mass;
    double radius;
    double x;
    double y;
    double vx;
    double vy;
} Body;

// Function for calculating the gravitational force between two bodies
double gravity(Body *a, Body *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dist = sqrt(dx * dx + dy * dy);
    double force = a->mass * b->mass / (dist * dist);
    return force;
}

// Function for updating the position and velocity of a body based on the gravitational force
void update_body(Body *b, double force_x, double force_y, double dt) {
    b->vx += force_x / b->mass * dt;
    b->vy += force_y / b->mass * dt;
    b->x += b->vx * dt;
    b->y += b->vy * dt;
}

// Function for calculating the total gravitational force acting on a body
void total_force(Body *b, Body *planet, double *force_x, double *force_y) {
    double dist = sqrt((planet->x - b->x) * (planet->x - b->x) + (planet->y - b->y) * (planet->y - b->y));
    double force = planet->mass / (dist * dist);
    *force_x = force * (planet->x - b->x) / dist;
    *force_y = force * (planet->y - b->y) / dist;
}

// Main function
int main() {
    // Initialize the planet and satellite
    Body planet = {
        .mass = 10000,
        .radius = 100,
        .x = 0,
        .y = 0,
        .vx = 0,
        .vy = 0
    };
    Body satellite = {
        .mass = 1,
        .radius = 1,
        .x = 10,
        .y = 0,
        .vx = 0,
        .vy = 0
    };

    // Initialize the time step
    double dt = 0.01;

    // Simulate the motion of the satellite
    for (int i = 0; i < 1000; i++) {
        // Calculate the total gravitational force acting on the satellite
        double force_x, force_y;
        total_force(&satellite, &planet, &force_x, &force_y);

        // Update the position and velocity of the satellite
        update_body(&satellite, force_x, force_y, dt);

        // Print the position and velocity of the satellite
        printf("Satellite position: (%lf, %lf)\n", satellite.x, satellite.y);
        printf("Satellite velocity: (%lf, %lf)\n", satellite.vx, satellite.vy);
    }

    return 0;
}