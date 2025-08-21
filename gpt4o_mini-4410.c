//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 50        // Width of the simulation space
#define HEIGHT 20       // Height of the simulation space
#define GRAVITY 0.5     // Gravitational pull on the ball
#define DAMPING 0.8     // Energy loss on each bounce
#define BOUNCES 15      // Number of times the ball will bounce

void drawBall(int position) {
    for (int i = 0; i < HEIGHT; i++) {
        if (i == position) {
            printf("O"); // Ball representation
        } else {
            printf(" "); // Empty space
        }
    }
    printf("\n");
}

int main() {
    int position = 0;        // Current position of the ball
    float velocity = 10.0;   // Initial upward velocity
    int bounces = 0;         // Bounce counter

    printf("Welcome to the Bouncing Ball Simulation!\n");
    printf("Let the joyful bouncing begin!\n\n");

    while (bounces < BOUNCES) {
        // Check for ground contact
        if (position >= HEIGHT - 1) {
            position = HEIGHT - 1; // Snap to bottom
            velocity = -velocity * DAMPING; // Reverse direction and apply damping
            bounces++; // Count the bounce
            printf("Bounced! Total bounces: %d\n", bounces);
        }

        // Update the ball's position
        position += (int)velocity;

        // Apply gravity
        velocity += GRAVITY;

        // Draw the ball
        printf("\033[H\033[J"); // Clear screen for better visualization
        drawBall(position);

        // Delay for a cheerful bouncing effect
        usleep(100000); // 0.1 seconds
    }

    printf("The ball has bounced %d times. What a joyful time!\n", bounces);
    printf("Thank you for watching! Until next time!\n");

    return 0;
}