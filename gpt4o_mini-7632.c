//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For usleep
#include <math.h>   // For fabs

#define WIDTH 40   // Width of the simulation field
#define HEIGHT 20  // Height of the simulation field
#define GRAVITY 0.2 // Gravity force
#define BOUNCE_FACTOR 0.8 // Energy loss on bounce

typedef struct {
    float x, y;   // Ball position
    float vx, vy; // Ball velocity
} Ball;

// Function to initialize the ball with a random position and velocity
void init_ball(Ball *ball) {
    ball->x = WIDTH / 2;         // Start in the middle
    ball->y = HEIGHT / 2;        // Start in the middle
    ball->vx = (rand() % 100 - 50) / 10.0; // Random horizontal velocity
    ball->vy = (rand() % 100 - 50) / 10.0; // Random vertical velocity
}

// Function to update the ball's position based on its velocity
void update_ball(Ball *ball) {
    // Update velocity due to gravity
    ball->vy += GRAVITY;

    // Update position
    ball->x += ball->vx;
    ball->y += ball->vy;

    // Check for collisions with the walls
    if (ball->x <= 0 || ball->x >= WIDTH) {
        ball->vx = -ball->vx * BOUNCE_FACTOR; // Reverse velocity and apply bounce factor
        ball->x = (ball->x < 0) ? 0 : WIDTH; // Stay within bounds
    }
    if (ball->y <= 0 || ball->y >= HEIGHT) {
        ball->vy = -ball->vy * BOUNCE_FACTOR; // Reverse velocity and apply bounce factor
        ball->y = (ball->y < 0) ? 0 : HEIGHT; // Stay within bounds
    }
}

// Function to draw the ball and the simulation field
void draw_field(Ball *ball) {
    system("clear"); // Clear the terminal for re-drawing the field

    // Draw the simulation field
    for (int y = 0; y <= HEIGHT; y++) {
        for (int x = 0; x <= WIDTH; x++) {
            if (x == (int)ball->x && y == (int)ball->y) {
                printf("O"); // Draw the ball
            } else {
                if (y == 0 || y == HEIGHT) {
                    printf("-"); // Draw top/bottom edge
                } else if (x == 0 || x == WIDTH) {
                    printf("|"); // Draw left/right edge
                } else {
                    printf(" "); // Empty space
                }
            }
        }
        printf("\n");
    }
}

// The main function to run the simulation
int main() {
    Ball ball;
    init_ball(&ball);

    // Main simulation loop
    while (1) {
        draw_field(&ball);
        update_ball(&ball);
        usleep(100000); // Delay to make the movement visible (~100ms)
    }

    return 0;
}