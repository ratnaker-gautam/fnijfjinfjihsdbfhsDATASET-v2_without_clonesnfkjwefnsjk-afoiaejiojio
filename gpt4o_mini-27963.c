//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity
#define TIME_STEP 0.01 // Time increment for simulation
#define NUM_BALLS 5 // Number of balls
#define SIMULATION_TIME 10.0 // Total time of simulation

typedef struct {
    double x; // Horizontal position
    double y; // Vertical position
    double vx; // Velocity in x
    double vy; // Velocity in y
    double mass; // Mass of the ball
} Ball;

// Function prototypes
void initialize_balls(Ball balls[], int n);
void update_positions(Ball balls[], int n, double dt);
void check_collisions(Ball balls[], int n);
void print_positions(Ball balls[], int n, double time);
void simulate(Ball balls[], int n);

int main() {
    Ball balls[NUM_BALLS];
    initialize_balls(balls, NUM_BALLS);
    simulate(balls, NUM_BALLS);
    
    return 0;
}

// Initialize ball parameters
void initialize_balls(Ball balls[], int n) {
    for (int i = 0; i < n; i++) {
        balls[i].x = (double)(rand() % 20); // Random x position
        balls[i].y = (double)(rand() % 20 + 10); // Random y position above ground
        balls[i].vx = (rand() % 20 - 10) * 0.5; // Random horizontal velocity
        balls[i].vy = (rand() % 20 - 10) * 0.5; // Random vertical velocity
        balls[i].mass = (double)(rand() % 10 + 1); // Random mass
    }
}

// Update the position of each ball based on its velocity
void update_positions(Ball balls[], int n, double dt) {
    for (int i = 0; i < n; i++) {
        balls[i].x += balls[i].vx * dt;
        balls[i].y += balls[i].vy * dt;
        
        // Gravity effects
        balls[i].vy -= G * dt;
        
        // Boundary conditions
        if (balls[i].y < 0) {
            balls[i].y = 0; // Reset to ground level
            balls[i].vy *= -0.6; // Reverse velocity with energy loss
        }

        if (balls[i].x < 0 || balls[i].x > 20) {
            balls[i].vx *= -0.8; // Reverse x-velocity with energy loss
            balls[i].x = fmax(0, fmin(balls[i].x, 20)); // Keep within bounds
        }
    }
}

// Check for collisions between balls
void check_collisions(Ball balls[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dist = sqrt(pow(balls[i].x - balls[j].x, 2) + pow(balls[i].y - balls[j].y, 2));
            if (dist < 1.0) { // Treating balls as point masses
                // Simple elastic collision response
                double temp_vx = balls[i].vx;
                double temp_vy = balls[i].vy;

                balls[i].vx = balls[j].vx;
                balls[i].vy = balls[j].vy;

                balls[j].vx = temp_vx;
                balls[j].vy = temp_vy;
            }
        }
    }
}

// Print current positions of the balls
void print_positions(Ball balls[], int n, double time) {
    printf("Time: %.2f seconds\n", time);
    for (int i = 0; i < n; i++) {
        printf("Ball %d -> Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
               i, balls[i].x, balls[i].y, balls[i].vx, balls[i].vy);
    }
    printf("\n");
}

// Simulate the motion of the balls
void simulate(Ball balls[], int n) {
    double time = 0.0;
    while (time < SIMULATION_TIME) {
        update_positions(balls, n, TIME_STEP);
        check_collisions(balls, n);
        print_positions(balls, n, time);
        usleep(100000); // Sleep for 0.1 seconds to slow down output
        time += TIME_STEP;
    }
}