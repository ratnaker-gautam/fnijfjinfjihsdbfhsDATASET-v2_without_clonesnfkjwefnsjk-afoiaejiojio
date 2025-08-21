//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <math.h>

// Constants
#define GRAVITY 9.81
#define AIR_RESISTANCE 0.1

// Ball properties
#define BALL_MASS 0.1
#define BALL_RADIUS 0.05
#define BALL_COLOR "red"

// Simulation parameters
#define TIME_STEP 0.01
#define MAX_TIME 20.0

// Global variables
double x, y, vx, vy, ax, ay;

// Function to update ball's position and velocity
void update_ball(void) {
    // Update position
    x += vx * TIME_STEP;
    y += vy * TIME_STEP;

    // Update velocity
    vx += ax * TIME_STEP;
    vy += ay * TIME_STEP;
}

// Function to simulate ball's motion
void simulate_ball(void) {
    // Initial conditions
    x = 0.0;
    y = 0.0;
    vx = 0.0;
    vy = -GRAVITY;
    ax = 0.0;
    ay = AIR_RESISTANCE * vx / BALL_MASS;

    // Main simulation loop
    for (double t = 0.0; t <= MAX_TIME; t += TIME_STEP) {
        // Update ball's position and velocity
        update_ball();

        // Print ball's current position and velocity
        printf("(%.2f, %.2f) (%.2f, %.2f)\n", x, y, vx, vy);

        // Sleep for a small amount of time to smooth out animation
        usleep(1000 * TIME_STEP);
    }
}

// Function to print program usage
void print_usage(void) {
    printf("Usage:./ball [time_step]\n");
    printf("       - time_step: simulation time step (default = 0.01)\n");
    printf("Example:./ball 0.002\n");
}

// Function to print version information
void print_version(void) {
    printf("Ball Simulation 1.0\n");
}

// Main function
int main(int argc, char *argv[]) {
    // Check for correct usage
    if (argc!= 2 && argc!= 3) {
        print_usage();
        return 1;
    }

    // Parse time step from command line argument
    double time_step = 0.01;
    if (argc == 3) {
        time_step = atof(argv[2]);
    }

    // Run simulation
    simulate_ball();

    // Print version information
    print_version();

    return 0;
}