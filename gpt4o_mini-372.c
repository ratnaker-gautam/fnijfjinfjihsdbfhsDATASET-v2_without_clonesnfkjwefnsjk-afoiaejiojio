//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // for usleep

#define GRAVITY 9.81 // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.1 // Time step for simulation (seconds)
#define BOUNCE_COEFFICIENT 0.8 // Energy loss on bounce

typedef struct {
    float height; // Current height of the ball
    float velocity; // Current velocity of the ball
} Ball;

void initialize_ball(Ball *ball, float initial_height) {
    ball->height = initial_height;
    ball->velocity = 0.0; // Starting with zero velocity
}

void update_ball(Ball *ball) {
    // Update ball's position and velocity
    ball->velocity -= GRAVITY * TIME_STEP; // Update velocity due to gravity
    ball->height += ball->velocity * TIME_STEP; // Update height based on velocity

    // Check for bounce
    if (ball->height <= 0) {
        ball->height = 0; // Reset height to ground level
        ball->velocity = -ball->velocity * BOUNCE_COEFFICIENT; // Reverse velocity with loss
    }
}

void display_ball_position(float height, int screen_height) {
    int position = (int)(screen_height - height);
    if (position < 0) position = 0; // Prevent going above screen
    if (position > screen_height) position = screen_height; // Prevent going below screen

    // Clear the console
    printf("\033[H\033[J"); // ANSI escape codes to clear the terminal

    // Display the ball's position
    for (int i = 0; i < screen_height; i++) {
        if (i == position) {
            printf("o\n"); // Ball representation
        } else {
            printf(" \n"); // Empty space
        }
    }
    printf("Height: %.2f m\n", height);
    fflush(stdout); // Flush output buffer for immediate display
}

int main() {
    Ball ball;
    float initial_height = 10.0; // Start height of the ball in meters
    int screen_height = 20; // Height of the display (in lines)

    // Initialize ball
    initialize_ball(&ball, initial_height);

    // Simulation loop
    while (1) {
        update_ball(&ball); // Update the ball's position and velocity
        display_ball_position(ball.height, screen_height); // Display the current position
        usleep(100000); // Sleep for 0.1 seconds (100 milliseconds)
    }

    return 0;
}