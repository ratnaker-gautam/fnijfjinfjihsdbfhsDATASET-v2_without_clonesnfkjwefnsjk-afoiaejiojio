//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <stdbool.h>

#define WIDTH 200
#define HEIGHT 100
#define GRAVITY 0.1
#define TIME_STEP 0.1
#define MAX_BALLS 10

typedef struct {
    float x, y;
    float vx, vy;
    char symbol;
} Ball;

Ball balls[MAX_BALLS];
int ball_count = 0;

void init_ball(Ball *ball, float x, float y, float vx, float vy, char symbol) {
    ball->x = x;
    ball->y = y;
    ball->vx = vx;
    ball->vy = vy;
    ball->symbol = symbol;
}

void update_ball(Ball *ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;
    
    // Apply gravity
    ball->vy += GRAVITY;
    
    // Check for wall collision
    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->vx = -ball->vx; // Reverse velocity
    }
    
    // Check for floor collision
    if (ball->y >= HEIGHT) {
        ball->y = HEIGHT; // Reset to ground level
        ball->vy = -ball->vy * 0.8; // Reduce velocity to simulate energy loss
    }
}

void draw_balls() {
    char screen[HEIGHT][WIDTH] = { ' ' }; // Create a clean screen 

    for (int i = 0; i < ball_count; i++) {
        int x = (int)balls[i].x;
        int y = (int)balls[i].y;
        
        if (y < HEIGHT && x >= 0 && x < WIDTH) {
            screen[y][x] = balls[i].symbol;
        }
    }

    // Display the screen
    printf("\033[H\033[J"); // Clear the console
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(screen[y][x]);
        }
        putchar('\n');
    }
}

void add_ball(float x, float y, float vx, float vy, char symbol) {
    if (ball_count < MAX_BALLS) {
        init_ball(&balls[ball_count], x, y, vx, vy, symbol);
        ball_count++;
    }
}

void wait_for_seconds(int seconds) {
    usleep(seconds * 1000000); // Convert seconds to microseconds
}

int main() {
    add_ball(10, 0, 1, 0, 'O');    // A bouncing ball
    add_ball(30, 0, -1.5, 0, 'X');  // Another bouncing ball
    add_ball(60, 0, 2, 0, '*');     // A third bouncing ball
    
    while (true) {
        for (int i = 0; i < ball_count; i++) {
            update_ball(&balls[i]);
        }
        draw_balls();
        wait_for_seconds(TIME_STEP);
    }

    return 0;
}