//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81         // Acceleration due to gravity
#define TIME_STEP 0.1  // Simulation time step
#define MAX_TIME 10.0  // Total simulation time

typedef struct {
    double x;         // X position
    double y;         // Y position
    double vx;       // X velocity
    double vy;       // Y velocity
    double radius;    // Radius for collision detection
} Particle;

void initialize_particle(Particle *p, double x, double y, double vx, double vy, double radius) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->radius = radius;
}

void update_particle(Particle *p) {
    // Update the velocity with gravity
    p->vy -= G * TIME_STEP;

    // Update the position using current velocity
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Check for ground collision
    if (p->y < p->radius) {
        p->y = p->radius;  // Snap to ground level
        p->vy = -p->vy;    // Bounce back
    }

    // Boundary conditions (left and right edges)
    if (p->x < p->radius || p->x > 80.0 - p->radius) {
        p->vx = -p->vx; // Reverse horizontal velocity on collision
    }

    // Log the particle's position
    printf("Particle Position -> X: %.2f, Y: %.2f\n", p->x, p->y);
}

void render_scene(Particle *p) {
    // Clear screen
    printf("\e[1;1H\e[2J"); // ANSI escape codes to clear the console
    for (int y = 0; y < 20; ++y) {
        for (int x = 0; x < 80; ++x) {
            if (fabs(x - p->x) < p->radius && fabs(y - p->y / 5) < p->radius) {
                printf("O"); // Draw the particle
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Particle p;
    initialize_particle(&p, 40.0, 10.0, 20.0, 45.0, 1.0); // Init particle at (40, 10)
    
    double simulation_time = 0.0;
    while (simulation_time < MAX_TIME) {
        update_particle(&p);
        render_scene(&p);
        usleep(100000); // Sleep for 0.1 seconds (100ms)
        simulation_time += TIME_STEP;
    }

    return 0;
}