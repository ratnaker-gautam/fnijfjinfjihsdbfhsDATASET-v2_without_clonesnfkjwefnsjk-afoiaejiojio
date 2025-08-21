//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define GRAVITY 9.81
#define TIME_DELTA 0.05
#define BOUNCE_DAMPING 0.8
#define SCREEN_HEIGHT 20
#define MAX_BOUNCES 10

typedef struct {
    float position;
    float velocity;
} Ball;

void update_ball_position(Ball* ball) {
    // Update the position using simple physics equations
    ball->velocity -= GRAVITY * TIME_DELTA;
    ball->position += ball->velocity * TIME_DELTA;

    // Bounce on the ground
    if (ball->position <= 0) {
        ball->position = 0; // Reset position to ground
        ball->velocity = -ball->velocity * BOUNCE_DAMPING; // Reverse and dampen velocity
    }
}

void draw_ball(float position) {
    // Clear the console
    printf("\033[H\033[J"); // ANSI escape codes to clear screen
    for (int i = 0; i < SCREEN_HEIGHT; i++) {
        if (i == (int)(SCREEN_HEIGHT - position)) {
            printf("O\n"); // Draw the ball
        } else {
            printf(" \n"); // Empty space
        }
    }
}

int main() {
    Ball ball;
    ball.position = 10.0; // Initial height
    ball.velocity = 0.0;  // Initial velocity

    printf("Welcome to the Bouncing Ball Simulation!\n");
    printf("Watch the ball bounce up and down with joy!\n");
    printf("Press Ctrl+C to exit the simulation.\n");

    for (int bounce_count = 0; bounce_count < MAX_BOUNCES; bounce_count++) {
        for (int t = 0; t < 20; t++) { // Simulate for a short duration
            update_ball_position(&ball);
            draw_ball(ball.position);
            usleep(50000); // Sleep for a short while (50ms)
        }
    }

    printf("The ball is out of bounces!\n");
    printf("Thanks for watching the ball's joyful journey!\n");
    return 0;
}