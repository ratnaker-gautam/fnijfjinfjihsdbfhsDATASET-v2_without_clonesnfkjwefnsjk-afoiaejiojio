//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define GRAVITY 9.81
#define TIME_STEP 0.1
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 20

typedef struct {
    float x, y;       // Position
    float vx, vy;    // Velocity
    float mass;      // Mass
} Ball;

void initialize_ball(Ball *ball, float mass, float initial_x, float initial_y, float initial_vx, float initial_vy) {
    ball->mass = mass;
    ball->x = initial_x;
    ball->y = initial_y;
    ball->vx = initial_vx;
    ball->vy = initial_vy;
}

void update_ball_position(Ball *ball) {
    // Update the velocity due to gravity
    ball->vy -= GRAVITY * TIME_STEP;
    
    // Update position based on velocity
    ball->x += ball->vx * TIME_STEP;
    ball->y += ball->vy * TIME_STEP;

    // Check for ground collision
    if (ball->y < 0) {
        ball->y = 0;
        ball->vy = -ball->vy * 0.9; // Bounce with energy loss
    }

    // Check for screen edges
    if (ball->x < 0 || ball->x > SCREEN_WIDTH) {
        ball->vx = -ball->vx; // Reverse direction on edge hit
    }
}

void draw_ball(Ball *ball) {
    int pos_x = (int)ball->x;
    int pos_y = (int)(SCREEN_HEIGHT - ball->y); // Invert y-axis
    
    // Clear the screen
    printf("\033[H\033[J");

    // Create the screen buffer
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        for (int j = 0; j < SCREEN_WIDTH; j++) {
            if (i == pos_y && j == pos_x) {
                printf("O"); // Draw the ball
            } else if (i == SCREEN_HEIGHT - 1) {
                printf("-"); // Draw ground
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

int main() {
    Ball ball;

    // Initialize the ball with mass 1 kg, starting at (10, 10) with an initial velocity of (2, 5)
    initialize_ball(&ball, 1.0, 10.0, 10.0, 2.0, 5.0);

    printf("Welcome to the Ball Physics Simulation!\n");
    printf("Watch the ball bounce around the screen, affected by gravity and collisions!\n");
    
    // Start the simulation loop
    while (1) {
        update_ball_position(&ball);
        draw_ball(&ball);
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}