//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81 // Acceleration due to gravity
#define TIME_STEP 0.01
#define MAX_BALLS 10

typedef struct {
    float x, y; // Position
    float vx, vy; // Velocity
    float radius;
    int is_active; // Ball's state
} Ball;

// Function prototypes
void initialize_ball(Ball *b, float x, float y, float vx, float vy, float radius);
void update_ball(Ball *b);
void print_ball_state(Ball *b);
void clear_console();

int main() {
    Ball balls[MAX_BALLS];
    int num_balls = 0;

    // Initialize balls
    initialize_ball(&balls[num_balls++], 2.0, 10.0, 0.5, 0.0, 0.5); // First ball
    initialize_ball(&balls[num_balls++], 4.0, 15.0, -1.0, 0.0, 0.3); // Second ball

    clear_console();
    while (num_balls > 0) {
        for (int i = 0; i < num_balls; i++) {
            if (balls[i].is_active) {
                update_ball(&balls[i]);
                print_ball_state(&balls[i]);
            }
        }
        usleep(100000); // Sleep for better visualization
        clear_console();
    }

    printf("All balls have fallen!\n");
    return 0;
}

void initialize_ball(Ball *b, float x, float y, float vx, float vy, float radius) {
    b->x = x;
    b->y = y;
    b->vx = vx;
    b->vy = vy;
    b->radius = radius;
    b->is_active = 1; // Ball is active
}

void update_ball(Ball *b) {
    if (b->y - b->radius > 0) {
        b->vy -= G * TIME_STEP; // Update velocity with gravity
        b->x += b->vx * TIME_STEP; // Update position
        b->y += b->vy * TIME_STEP; // Update position
    } else {
        b->is_active = 0; // Ball has hit the ground and is now inactive
    }
}

void print_ball_state(Ball *b) {
    printf("Ball state:\n");
    printf("Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f) | Radius: %.2f\n", 
           b->x, b->y, b->vx, b->vy, b->radius);
}

void clear_console() {
    printf("\033[H\033[J"); // ANSI escape code to clear the console
}