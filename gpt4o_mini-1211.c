//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1   // Simulation time step in seconds

typedef struct {
    double mass;  // mass in kilograms
    double x;     // x position in meters
    double y;     // y position in meters
    double vx;    // velocity in x in meters per second
    double vy;    // velocity in y in meters per second
} Planet;

void initialize_planet(Planet *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return 0; // Avoid division by zero

    return (G * p1->mass * p2->mass) / (distance * distance);
}

void update_velocity(Planet *p1, Planet *p2) {
    double force = calculate_gravitational_force(p1, p2);
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Avoid division by zero
    
    double fx = force * (dx / distance); // Force in x direction
    double fy = force * (dy / distance); // Force in y direction
    
    // Update velocities
    p1->vx += fx / p1->mass * TIME_STEP;
    p1->vy += fy / p1->mass * TIME_STEP;
    p2->vx -= fx / p2->mass * TIME_STEP;
    p2->vy -= fy / p2->mass * TIME_STEP;
}

void update_position(Planet *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
}

void print_planet_info(Planet *p) {
    printf("Mass: %.2e kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
           p->mass, p->x, p->y, p->vx, p->vy);
}

void run_simulation(Planet *p1, Planet *p2, int iterations) {
    for (int i = 0; i < iterations; i++) {
        printf("Time: %d seconds\n", i);
        print_planet_info(p1);
        print_planet_info(p2);
        
        // Update velocities based on the gravitational attraction
        update_velocity(p1, p2);
        
        // Update positions based on new velocities
        update_position(p1);
        update_position(p2);

        sleep(1); // Pause for visual effect; can be adjusted/delete if not needed
        printf("\n-----\n");
    }
}

int main() {
    Planet earth, moon;
    
    initialize_planet(&earth, 5.972e24, 0, 0, 0, 0);  // Earth
    initialize_planet(&moon, 7.34767309e22, 384400000, 0, 0, 1022); // Moon

    int iterations = 10;  // Set number of iterations for simulation

    run_simulation(&earth, &moon, iterations);
    
    return 0;
}