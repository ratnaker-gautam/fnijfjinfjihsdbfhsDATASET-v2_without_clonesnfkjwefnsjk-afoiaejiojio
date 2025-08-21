//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity (m/s^2)
#define SIMULATION_TIME 10 // Total time to simulate (seconds)
#define TIME_STEP 0.1 // Time step for simulation (seconds)
#define INITIAL_VELOCITY 50 // Initial velocity of the projectile (m/s)
#define ANGLE 45 // Launch angle in degrees

void display_trajectory(double x, double y) {
    int i;
    for (i = 0; i < (int)(x / 2); ++i) {
        printf(" ");
    }
    printf("*\n");
}

int main() {
    double angle_rad = ANGLE * (M_PI / 180.0); // Convert angle to radians
    double velocity_x = INITIAL_VELOCITY * cos(angle_rad); // Component of velocity in x direction
    double velocity_y = INITIAL_VELOCITY * sin(angle_rad); // Component of velocity in y direction

    double time, x, y;

    printf("Projectile Motion Simulation\n");
    printf("Initial Velocity: %.2f m/s\n", INITIAL_VELOCITY);
    printf("Launch Angle: %d degrees\n", ANGLE);
    printf("Simulating...\n\n");

    for (time = 0; time <= SIMULATION_TIME; time += TIME_STEP) {
        // Update positions based on projectile motion equations
        x = velocity_x * time; // Horizontal position
        y = (velocity_y * time) - (0.5 * G * time * time); // Vertical position

        // Stop if the projectile hits the ground
        if (y < 0) {
            y = 0; // Force y to zero to represent ground hit
        }

        // Display the trajectory
        printf("Time: %.1f s | Position: (%.2f, %.2f)\n", time, x, y);
        display_trajectory(x, y);
        
        // Pause for a moment to better visualize the trajectory
        usleep(50000); // Sleep for 50 milliseconds
    }

    printf("Simulation Ended. The projectile has hit the ground.\n");

    return 0;
}