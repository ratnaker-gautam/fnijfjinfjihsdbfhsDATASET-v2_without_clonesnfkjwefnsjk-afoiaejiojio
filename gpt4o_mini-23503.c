//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81      // Acceleration due to gravity in m/s^2
#define TIME_STEP 0.1 // Time step for the simulation
#define NUM_STEPS 500 // Total simulation steps
#define INITIAL_VELOCITY 100.0 // Initial velocity in m/s
#define LAUNCH_ANGLE 45.0 // Launch angle in degrees

typedef struct {
    double x;         // x-coordinate
    double y;         // y-coordinate
    double vx;       // velocity in x-direction
    double vy;       // velocity in y-direction
} Projectile;

void initialize(Projectile *p) {
    // Convert angle to radians for mathematical calculations
    double angle_rad = LAUNCH_ANGLE * (M_PI / 180.0);
    // Set initial position
    p->x = 0.0;
    p->y = 0.0;
    // Set initial velocities
    p->vx = INITIAL_VELOCITY * cos(angle_rad);
    p->vy = INITIAL_VELOCITY * sin(angle_rad);
}

void update_position(Projectile *p) {
    // Update position using the current velocities
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
    // Update the y-velocity due to gravity
    p->vy -= G * TIME_STEP;
}

int main() {
    Projectile projectile;
    initialize(&projectile);

    printf("Simulating projectile motion...\n");
    printf("Initial velocity: %.2f m/s, Launch angle: %.2f degrees\n", INITIAL_VELOCITY, LAUNCH_ANGLE);
    printf("Time(s)      Position (m)     Velocity (m/s)\n");
    printf("------------------------------------------------\n");
    
    for (int step = 0; step < NUM_STEPS; step++) {
        // Update position and velocity
        update_position(&projectile);

        // Print the current state
        printf("%.2f\t\t(%.2f, %.2f)\t(%.2f, %.2f)\n",
               step * TIME_STEP,
               projectile.x, 
               projectile.y, 
               projectile.vx, 
               projectile.vy);

        // Pause for a brief moment to observe the simulation output
        usleep(100000); // Sleep for 100 milliseconds
        if (projectile.y < 0) {
            printf("Projectile has hit the ground!\n");
            break;
        }
    }

    printf("Simulation complete.\n");
    return 0;
}