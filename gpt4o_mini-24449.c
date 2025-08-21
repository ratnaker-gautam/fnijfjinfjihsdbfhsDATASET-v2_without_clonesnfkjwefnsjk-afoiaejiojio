//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 1   // seconds for each simulation step
#define NUM_PLANETS 3 // number of planets
#define MAX_X 100     // boundaries for x-coordinates
#define MAX_Y 100     // boundaries for y-coordinates

typedef struct {
    double mass;
    double x, y; // position
    double vx, vy; // velocity
} Planet;

void initialize_planets(Planet planets[]) {
    planets[0] = (Planet){5.972e24, 0, 0, 0, 0};           // Earth
    planets[1] = (Planet){7.348e22, 0.3844e7, 0, 0, 1};   // Moon
    planets[2] = (Planet){1.989e30, -1.496e11, 0, 0, 29.79e3}; // Sun
}

void update_position(Planet* planet) {
    planet->x += planet->vx * TIME_STEP;
    planet->y += planet->vy * TIME_STEP;
}

void apply_gravity(Planet* p1, Planet* p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Avoid division by zero

    double force = (G * p1->mass * p2->mass) / (distance * distance);
    double ax = (force * dx / distance) / p1->mass;
    double ay = (force * dy / distance) / p1->mass;

    p1->vx += ax * TIME_STEP;
    p1->vy += ay * TIME_STEP;
}

void simulate(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                apply_gravity(&planets[i], &planets[j]);
            }
        }
    }
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        update_position(&planets[i]);
    }
}

void print_positions(Planet planets[]) {
    printf("Current positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Mass: %.2e kg, Position: (%.2f, %.2f)\n", 
            i, planets[i].mass, planets[i].x, planets[i].y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    for (int step = 0; step < 10; step++) { // Run for 10 time steps
        print_positions(planets);
        simulate(planets);
        usleep(500000); // Sleep for 0.5 seconds (500 ms)
    }

    return 0;
}