//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81 // Acceleration due to gravity (m/s^2)
#define DT 0.01 // Time step (s)
#define MAX_TIME 10 // Total time for simulation (s)

typedef struct {
    double x; // Position in x (m)
    double y; // Position in y (m)
    double vx; // Velocity in x (m/s)
    double vy; // Velocity in y (m/s)
} Ball;

void initialize_ball(Ball *ball, double x, double y, double vx, double vy) {
    ball->x = x;
    ball->y = y;
    ball->vx = vx;
    ball->vy = vy;
}

void update_ball(Ball *ball) {
    // Update velocities
    ball->vy -= GRAVITY * DT; // Apply gravity
    
    // Update positions
    ball->x += ball->vx * DT;
    ball->y += ball->vy * DT;
}

void print_ball_position(const Ball *ball, double time) {
    printf("Time: %.2f s | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
           time, ball->x, ball->y, ball->vx, ball->vy);
}

int main() {
    Ball ball;
    double time;

    // Initialize the ball with position (0, 10) meters and velocity (1, 0) m/s
    initialize_ball(&ball, 0.0, 10.0, 1.0, 0.0);
    
    // Open file for writing simulation data
    FILE *file = fopen("ball_simulation.csv", "w");
    if (!file) {
        fprintf(stderr, "Error opening file for writing.\n");
        return EXIT_FAILURE;
    }
    
    fprintf(file, "Time,s,x,y,vx,vy\n"); // CSV header

    // Simulation loop
    for (time = 0; time <= MAX_TIME; time += DT) {
        // Print and save the current state
        print_ball_position(&ball, time);
        fprintf(file, "%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                time, ball.x, ball.y, ball.vx, ball.vy);
        
        // Update ball position and velocity
        update_ball(&ball);
        
        // Check for ground collision
        if (ball.y <= 0.0) {
            // Reflect the velocity on collision (bounce effect)
            ball.y = 0.0; // Reset position to ground level
            ball.vy = -ball.vy * 0.9; // Reverse and reduce velocity to simulate energy loss
        }
    }

    fclose(file);
    printf("Simulation finished and data saved to ball_simulation.csv\n");
    
    return EXIT_SUCCESS;
}