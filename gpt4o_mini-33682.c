//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define G 9.81            // Acceleration due to gravity (m/s^2)
#define TIME_STEP 0.05    // Time increment for each update (seconds)
#define BOUNCE_DAMPING 0.7 // Coefficient of restitution (bounciness)
#define GROUND_LEVEL 0.0  // Y-level representing the ground

typedef struct {
    float x;     // Position on the X axis
    float y;     // Position on the Y axis
    float vy;    // Velocity in the Y direction
} Ball;

void update_ball_position(Ball *ball) {
    ball->vy -= G * TIME_STEP;  // Update the vertical velocity due to gravity
    ball->y += ball->vy * TIME_STEP;  // Update the vertical position based on velocity
    
    // Check for collision with the ground
    if (ball->y <= GROUND_LEVEL) {
        ball->y = GROUND_LEVEL;                   // Reset position to ground level
        ball->vy = -ball->vy * BOUNCE_DAMPING;   // Reverse direction and dampen velocity
    }
}

void draw_ball(Ball ball) {
    // Clear the console (non-portable way, but works for Linux)
    printf("\033[H\033[J");
    
    // Draw the ground
    for (int i = 0; i < 20; i++) {
        if (i == 19) {
            printf("===================================\n");
        } else {
            printf("\n");
        }
    }

    // Draw the ball's position
    int ball_height = (int)(ball.y / 5); // Scale position for the drawing
    for (int j = 0; j < ball_height; j++) {
        printf("\n");
    }
    
    printf("           O\n"); // The Ball representation
    printf("===================================\n");
}

int main() {
    Ball ball = {0.0f, 50.0f, 0.0f}; // Start ball at x=0, y=50 with 0 initial velocity

    while (1) {
        update_ball_position(&ball); // Update ball physics
        draw_ball(ball);             // Render ball position
        usleep(50000);               // Sleep for a short duration (50ms)
    }
    
    return 0;
}