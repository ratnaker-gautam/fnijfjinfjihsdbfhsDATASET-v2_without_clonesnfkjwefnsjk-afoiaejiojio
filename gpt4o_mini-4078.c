//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define GRAVITY 0.2
#define BOUNCE_DAMPING 0.9

typedef struct {
    float x;
    float y;
    float vx; // velocity in the x direction
    float vy; // velocity in the y direction
} Ball;

void init_ball(Ball *ball) {
    ball->x = WIDTH / 2; // Start in the middle of the screen
    ball->y = 0;         // Start at the top
    ball->vx = (rand() % 5 - 2) + 0.1; // Random horizontal velocity
    ball->vy = 0;       // Start with no vertical velocity
}

void update_ball(Ball *ball) {
    // Apply gravity
    ball->vy += GRAVITY;

    // Update position
    ball->x += ball->vx;
    ball->y += ball->vy;

    // Check for collision with ground
    if (ball->y >= HEIGHT - 1) {
        ball->y = HEIGHT - 1; // Stay above the ground
        ball->vy = -ball->vy * BOUNCE_DAMPING; // Reverse velocity with damping
    }

    // Check for collision with left and right walls
    if (ball->x <= 0 || ball->x >= WIDTH - 1) {
        ball->vx = -ball->vx; // Reverse horizontal velocity
    }
}

void draw_ball(Ball *ball) {
    // Clear screen
    printf("\033[H\033[J");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if ((int)ball->x == x && (int)ball->y == y) {
                printf("O"); // Draw the ball
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Ball ball;
    init_ball(&ball);

    while (1) {
        update_ball(&ball);
        draw_ball(&ball);
        usleep(50000); // Pause for a bit to slow down the simulation
    }

    return 0;
}