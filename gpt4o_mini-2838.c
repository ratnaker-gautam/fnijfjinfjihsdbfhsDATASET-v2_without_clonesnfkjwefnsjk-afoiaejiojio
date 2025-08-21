//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: real-life
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant

typedef struct {
    double mass; // Mass of the planet or object
    double x;    // X position
    double y;    // Y position
    double vx;   // Velocity in X direction
    double vy;   // Velocity in Y direction
} Planet;

void initialize_planet(Planet *planet, double mass, double x, double y, double vx, double vy) {
    planet->mass = mass;
    planet->x = x;
    planet->y = y;
    planet->vx = vx;
    planet->vy = vy;
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double distance;
    distance = sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
    if (distance == 0) return 0; // Prevent division by zero

    // Gravitational force formula
    return (G * p1->mass * p2->mass) / (distance * distance);
}

void update_velocity(Planet *p1, Planet *p2, double dt) {
    double force = calculate_gravitational_force(p1, p2);
    double distance = sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
    if (distance == 0) return; // Prevent division by zero
    
    double ax = (force / p1->mass) * ((p2->x - p1->x) / distance);
    double ay = (force / p1->mass) * ((p2->y - p1->y) / distance);

    p1->vx += ax * dt;
    p1->vy += ay * dt;
}

void update_position(Planet *planet, double dt) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
}

void print_planet_status(Planet *planet) {
    printf("Planet Mass: %.2e kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
           planet->mass, planet->x, planet->y, planet->vx, planet->vy);
}

int main() {
    Planet earth;
    Planet moon;

    // Initialize Earth
    initialize_planet(&earth, 5.972e24, 0.0, 0.0, 0.0, 0.0); // Mass of Earth, position at origin

    // Initialize Moon
    initialize_planet(&moon, 7.34767309e22, 384400000.0, 0.0, 0.0, 1022.0); // Moon at 384400 km, initial velocity

    const double dt = 1.0; // Time step in seconds
    const int num_steps = 10000; // Number of simulation steps

    printf("Starting gravity simulation...\n");
    for (int i = 0; i < num_steps; i++) {
        update_velocity(&moon, &earth, dt);
        update_position(&moon, dt);

        // Print status every 1000 steps
        if (i % 1000 == 0) {
            printf("Step %d:\n", i);
            print_planet_status(&earth);
            print_planet_status(&moon);
        }
    }

    return 0;
}