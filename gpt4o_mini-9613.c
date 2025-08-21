//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define GRAVITY 9.81

typedef struct {
    double x, y;  // Position
    double vx, vy; // Velocity
    double ax, ay; // Acceleration
    double mass;  // Mass
    double radius; // Radius for collision
} Ball;

// Function prototypes
void initializeBall(Ball *b, double x, double y, double vx, double vy, double mass);
void updatePosition(Ball *b, double dt);
void applyGravity(Ball *b);
void checkCollision(Ball *a, Ball *b);
void printBallState(Ball *b);

int main() {
    srand(time(NULL));  // Seed the random number generator

    // Creating two balls with random initial conditions
    Ball ball1, ball2;
    
    // Initialize balls with random positions and velocities
    initializeBall(&ball1, 0.0, 100.0, (rand() % 100 - 50) / 10.0, (rand() % 100 - 50) / 10.0, 1.0);
    initializeBall(&ball2, 50.0, 50.0, (rand() % 100 - 50) / 10.0, (rand() % 100 - 50) / 10.0, 1.0);

    double dt = 0.02; // Time step for the simulation
    double totalTime = 10.0; // Total simulation time

    for (double t = 0; t < totalTime; t += dt) {
        // Apply gravity to each ball
        applyGravity(&ball1);
        applyGravity(&ball2);
        
        // Update the position of each ball
        updatePosition(&ball1, dt);
        updatePosition(&ball2, dt);
        
        // Check for collision between balls
        checkCollision(&ball1, &ball2);
        
        // Print state of both balls
        printBallState(&ball1);
        printBallState(&ball2);
        
        // Delay output to visualize simulation step
        usleep(50000);  // Sleep for 50 milliseconds
    }

    return 0;
}

// Function to initialize a ball
void initializeBall(Ball *b, double x, double y, double vx, double vy, double mass) {
    b->x = x;
    b->y = y;
    b->vx = vx;
    b->vy = vy;
    b->ax = 0;
    b->ay = -GRAVITY; // gravitational acceleration downwards
    b->mass = mass;
    b->radius = 0.5; // Assume a unit radius for collision checks
}

// Function to update the position of the ball
void updatePosition(Ball *b, double dt) {
    b->vx += b->ax * dt; // update velocity in x
    b->vy += b->ay * dt; // update velocity in y
    b->x += b->vx * dt; // update position in x
    b->y += b->vy * dt; // update position in y

    // Bounce back if hitting ground
    if (b->y < b->radius) {
        b->y = b->radius; // Set position above ground
        b->vy = -b->vy * 0.9; // Reflect and lose some energy
    }
}

// Function to apply gravity
void applyGravity(Ball *b) {
    // Gravity is already applied in updatePosition, no extra code needed here
}

// Function to check for collisions between two balls
void checkCollision(Ball *a, Ball *b) {
    double distance = sqrt(pow(a->x - b->x, 2) + pow(a->y - b->y, 2));
    
    if (distance < a->radius + b->radius) {
        // Upon collision, simply reflect the velocities
        double tempVx = a->vx;
        double tempVy = a->vy;
        a->vx = b->vx;
        a->vy = b->vy;
        b->vx = tempVx;
        b->vy = tempVy;

        // Adjust the positions to avoid sticking
        double overlap = (a->radius + b->radius) - distance;
        double angle = atan2(b->y - a->y, b->x - a->x);
        
        a->x -= overlap * 0.5 * cos(angle);
        a->y -= overlap * 0.5 * sin(angle);
        b->x += overlap * 0.5 * cos(angle);
        b->y += overlap * 0.5 * sin(angle);
    }
}

// Print the current state of the ball
void printBallState(Ball *b) {
    printf("Ball at (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", b->x, b->y, b->vx, b->vy);
}