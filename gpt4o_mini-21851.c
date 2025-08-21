//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <math.h>

#define GRAVITY_CONSTANT 6.67430e-11 // Gravitational constant in m^3 kg^-1 s^-2
#define TIME_STEP 0.01 // Time step in seconds
#define MAX_STEPS 10000 // Maximum simulation steps

typedef struct {
    double mass; // Mass in kg
    double pos[2]; // Position (x, y) in meters
    double vel[2]; // Velocity (vx, vy) in m/s
} Planet;

void initialize_planet(Planet *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->pos[0] = x;
    p->pos[1] = y;
    p->vel[0] = vx;
    p->vel[1] = vy;
}

void update_position(Planet *p) {
    p->pos[0] += p->vel[0] * TIME_STEP;
    p->pos[1] += p->vel[1] * TIME_STEP;
}

void apply_gravity(Planet *a, Planet *b) {
    double dx = b->pos[0] - a->pos[0];
    double dy = b->pos[1] - a->pos[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Avoid division by zero
    
    double force = (GRAVITY_CONSTANT * a->mass * b->mass) / (distance * distance);
    
    double fx = force * (dx / distance);
    double fy = force * (dy / distance);
    
    a->vel[0] += fx / a->mass * TIME_STEP;
    a->vel[1] += fy / a->mass * TIME_STEP;
}

void print_planet(const Planet *p) {
    printf("Mass: %.2e kg, Position: (%.2f, %.2f) m, Velocity: (%.2f, %.2f) m/s\n", 
            p->mass, p->pos[0], p->pos[1], p->vel[0], p->vel[1]);
}

int main() {
    Planet earth, moon;
    
    // Initialize the Earth and Moon
    initialize_planet(&earth, 5.972e24, 0, 0, 0, 0); // Earth's mass and initial position
    initialize_planet(&moon, 7.348e22, 384400000, 0, 0, 1022); // Moon's mass and initial position
    
    // Simulation Loop
    for (int step = 0; step < MAX_STEPS; step++) {
        apply_gravity(&earth, &moon);
        apply_gravity(&moon, &earth);
        
        update_position(&earth);
        update_position(&moon);
        
        if (step % 100 == 0) {
            printf("Step %d:\n", step);
            print_planet(&earth);
            print_planet(&moon);
            printf("\n");
        }
    }
    
    return 0;
}