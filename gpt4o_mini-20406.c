//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.81

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

void update_position(Particle *p, double time_step) {
    p->x += p->vx * time_step;
    p->y += p->vy * time_step - 0.5 * GRAVITY * time_step * time_step;
    p->vy -= GRAVITY * time_step;
}

void print_particle_info(int step, Particle *p) {
    printf("Step %d: Position (%.2f, %.2f), Velocity (%.2f, %.2f)\n",
           step, p->x, p->y, p->vx, p->vy);
}

int detect_collisions(Particle *p, double ground_level) {
    if (p->y <= ground_level) {
        p->y = ground_level;
        p->vy = -p->vy * 0.8; // simulate a bounce with energy loss
        return 1; // collision happened
    }
    return 0; // no collision
}

int main() {
    Particle p;
    double time_step = 0.1;
    int steps = 100;
    double ground_level = 0.0;

    // Initial conditions for the particle: position and velocity
    p.x = 0.0;       // Starting position at the origin
    p.y = 10.0;      // Initial height
    p.vx = 2.0;      // Horizontal velocity
    p.vy = 0.0;      // Initial vertical velocity

    printf("Sherlock Holmes Physics Simulation\n");
    printf("An object is thrown with an initial height of 10m and a horizontal velocity.\n");
    printf("Ground level is set at y = %.2f\n", ground_level);
    printf("Time step: %.1f seconds\n\n", time_step);

    for (int i = 0; i <= steps; i++) {
        print_particle_info(i, &p);

        // Update the particle position
        update_position(&p, time_step);

        // Check for collisions
        if (detect_collisions(&p, ground_level)) {
            printf("A collision has occurred! The particle bounced back.\n");
        }

        // Add a pause to observe the changes
        usleep(100000); // Sleep for 0.1 seconds
    }

    printf("\nThe simulation has concluded. The particle's journey has been tracked.\n");
    return 0;
}