//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.1 // Time step for the simulation

typedef struct {
    char name[30];
    double mass; // in kilograms
    double posX; // X position in meters
    double posY; // Y position in meters
    double velX; // X velocity in meters/second
    double velY; // Y velocity in meters/second
} Planet;

void initialize_planet(Planet *p, const char *name, double mass, double posX, double posY, double velX, double velY) {
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->mass = mass;
    p->posX = posX;
    p->posY = posY;
    p->velX = velX;
    p->velY = velY;
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double distX = p2->posX - p1->posX;
    double distY = p2->posY - p1->posY;
    double distance = sqrt(distX * distX + distY * distY);
    
    if (distance == 0) return 0; // Avoid division by zero
    
    return (G * p1->mass * p2->mass) / (distance * distance);
}

void update_velocity(Planet *p1, Planet *p2) {
    double force = calculate_gravitational_force(p1, p2);
    
    // Calculate the angle for direction of force
    double angle = atan2((p2->posY - p1->posY), (p2->posX - p1->posX));
    
    // Update velocities based on the gravitational force
    double acceleration = force / p1->mass; // F = m*a => a = F/m
    p1->velX += acceleration * cos(angle) * TIME_STEP;
    p1->velY += acceleration * sin(angle) * TIME_STEP;
}

void update_position(Planet *p) {
    p->posX += p->velX * TIME_STEP;
    p->posY += p->velY * TIME_STEP;
}

void print_planet_state(Planet *p, int step) {
    printf("Step: %d | %s - Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
           step, p->name, p->posX, p->posY, p->velX, p->velY);
}

int main() {
    // Create planets
    Planet earth, moon;

    initialize_planet(&earth, "Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0);
    initialize_planet(&moon, "Moon", 7.342e22, 384400000.0, 0.0, 0.0, 1022.0);

    int total_steps = 100;

    // Simulation loop
    for (int step = 0; step < total_steps; step++) {
        // Update velocities
        update_velocity(&earth, &moon);
        update_velocity(&moon, &earth); // Mutual gravitational pull

        // Update positions
        update_position(&earth);
        update_position(&moon);

        // Print the current state of the planets
        print_planet_state(&earth, step);
        print_planet_state(&moon, step);
        
        usleep(100000); // Sleep for a short duration for better visualization
    }

    return 0;
}