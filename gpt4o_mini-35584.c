//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11  // gravitational constant in m^3 kg^-1 s^-2
#define TIMESTEP 1.0   // time step in seconds
#define MAX_POSITION 100.0  // bounds for display

typedef struct {
    double mass;       // mass of the planet (kg)
    double x, y;      // current position of the planet (m)
    double vx, vy;    // current velocity of the planet (m/s)
} Planet;

void print_position(Planet *p1, Planet *p2) {
    printf("Positions -> Planet 1: (%.2f, %.2f), Planet 2: (%.2f, %.2f)\n", p1->x, p1->y, p2->x, p2->y);
}

void update_position(Planet *p1, Planet *p2) {
    // Calculate distance vectors
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Prevent division by zero
    if (distance == 0) return; 

    // Calculate gravitational force
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    
    // Calculate acceleration
    double ax1 = force * dx / (p1->mass * distance);
    double ay1 = force * dy / (p1->mass * distance);
    double ax2 = -force * dx / (p2->mass * distance);
    double ay2 = -force * dy / (p2->mass * distance);

    // Update velocities
    p1->vx += ax1 * TIMESTEP;
    p1->vy += ay1 * TIMESTEP;
    p2->vx += ax2 * TIMESTEP;
    p2->vy += ay2 * TIMESTEP;

    // Update positions
    p1->x += p1->vx * TIMESTEP;
    p1->y += p1->vy * TIMESTEP;
    p2->x += p2->vx * TIMESTEP;
    p2->y += p2->vy * TIMESTEP;
}

void check_boundaries(Planet *p) {
    // Reflect if outside boundaries (for visualization)
    if (p->x < -MAX_POSITION || p->x > MAX_POSITION) {
        p->vx = -p->vx;
    }
    if (p->y < -MAX_POSITION || p->y > MAX_POSITION) {
        p->vy = -p->vy;
    }
}

int main() {
    Planet planet1, planet2;

    // Input for Planet 1
    printf("Enter mass of Planet 1 (kg): ");
    scanf("%lf", &planet1.mass);
    printf("Enter initial position of Planet 1 (x y in meters): ");
    scanf("%lf %lf", &planet1.x, &planet1.y);
    printf("Enter initial velocity of Planet 1 (vx vy in meters/second): ");
    scanf("%lf %lf", &planet1.vx, &planet1.vy);

    // Input for Planet 2
    printf("Enter mass of Planet 2 (kg): ");
    scanf("%lf", &planet2.mass);
    printf("Enter initial position of Planet 2 (x y in meters): ");
    scanf("%lf %lf", &planet2.x, &planet2.y);
    printf("Enter initial velocity of Planet 2 (vx vy in meters/second): ");
    scanf("%lf %lf", &planet2.vx, &planet2.vy);

    printf("Simulating planetary motion. Press Ctrl+C to stop.\n");

    while (1) {
        print_position(&planet1, &planet2);
        update_position(&planet1, &planet2);
        check_boundaries(&planet1);
        check_boundaries(&planet2);
        usleep(1000000); // Sleep for 1 second
    }

    return 0;
}