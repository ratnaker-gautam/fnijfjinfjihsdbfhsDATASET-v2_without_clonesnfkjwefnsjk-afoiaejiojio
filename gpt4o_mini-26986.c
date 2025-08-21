//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // For usleep
#include <math.h>

#define GRAVITY 9.81   // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.1  // Time step for the simulation (s)
#define BOUNCE_REDUCE 0.75  // Energy lost during each bounce

// Structure to hold the properties of the ball
typedef struct {
    double height;  // Current height of the ball
    double speed;   // Current speed of the ball
} Ball;

// Function to update the ball's position and speed
void update_ball(Ball *ball) {
    // Update the speed due to gravity
    ball->speed -= GRAVITY * TIME_STEP;

    // Update the height based on the current speed
    ball->height += ball->speed * TIME_STEP;

    // Check for bounce
    if (ball->height <= 0) {
        ball->height = 0; // Reset height to the ground
        ball->speed = -ball->speed * BOUNCE_REDUCE; // Reverse speed and reduce
    }
}

// Function to print the current state of the ball
void print_ball_state(double time, Ball *ball) {
    printf("Time: %.2f s, Height: %.2f m, Speed: %.2f m/s\n",
           time, ball->height, ball->speed);
}

int main() {
    // Initializing the ball
    Ball ball;
    ball.height = 10.0;  // Starting height (meters)
    ball.speed = 0.0;     // Starting speed (m/s)

    double total_time = 5.0; // Total simulation time (seconds)
    double time_elapsed = 0.0; // Variable to track elapsed time

    printf("Physics Simulation: Bouncing Ball\n");
    printf("Initial height: %.2f m\n", ball.height);
    printf("Gravity: %.2f m/s^2\n", GRAVITY);
    printf("Energy loss on bounce: %.2f\n", 1 - BOUNCE_REDUCE);
    printf("Press Ctrl+C to stop the simulation at any time.\n\n");

    // Simulation loop
    while (time_elapsed < total_time) {
        update_ball(&ball);       // Update the ball's movement
        print_ball_state(time_elapsed, &ball); // Print current state

        time_elapsed += TIME_STEP;    // Increment elapsed time
        usleep(100000);               // Sleep for 100 ms for visualization
    }

    printf("\nSimulation ended after %.2f seconds. Goodbye!\n", total_time);
    return 0;
}