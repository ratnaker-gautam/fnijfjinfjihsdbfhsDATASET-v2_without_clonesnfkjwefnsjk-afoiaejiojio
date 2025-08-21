//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 25

// Ball properties
#define BALL_RADIUS 2
#define BALL_SPEED 1

// Gravity
#define GRAVITY 0.2f

// Ball structure
typedef struct {
    float x, y;
    float vx, vy;
} Ball;

// Initialize the ball
void initBall(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->vx = BALL_SPEED;
    ball->vy = BALL_SPEED;
}

// Update the ball's position
void updateBall(Ball *ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;
    
    // Bounce off the walls
    if (ball->x < 0 || ball->x > WIDTH) {
        ball->vx *= -1;
    }
    if (ball->y < 0 || ball->y > HEIGHT) {
        ball->vy *= -1;
    }
    
    // Apply gravity
    ball->vy += GRAVITY;
}

// Draw the ball
void drawBall(Ball *ball) {
    for (int i = -BALL_RADIUS; i <= BALL_RADIUS; i++) {
        for (int j = -BALL_RADIUS; j <= BALL_RADIUS; j++) {
            if (i * i + j * j <= BALL_RADIUS * BALL_RADIUS) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the ball
    Ball ball;
    initBall(&ball);
    
    // Main loop
    while (1) {
        // Update the ball's position
        updateBall(&ball);
        
        // Clear the screen
        printf("\033[2J");
        
        // Draw the ball
        drawBall(&ball);
        
        // Sleep for a bit
        usleep(100000);
    }
    
    return 0;
}