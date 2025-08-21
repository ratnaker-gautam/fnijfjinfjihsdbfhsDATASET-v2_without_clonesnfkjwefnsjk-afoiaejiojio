//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159
#define WIDTH 40
#define HEIGHT 20
#define GRAVITY 0.1
#define AIR_RESISTANCE 0.01
#define TIME_STEP 0.1

typedef struct {
    double x, y;
    double vx, vy;
    char symbol;
} Ball;

void initialize_ball(Ball *ball, char symbol, double x, double y, double vx, double vy) {
    ball->x = x;
    ball->y = y;
    ball->vx = vx;
    ball->vy = vy;
    ball->symbol = symbol;
}

void update_ball(Ball *ball) {
    // Gravity effect
    ball->vy += GRAVITY;
    
    // Air resistance effect
    ball->vx *= (1 - AIR_RESISTANCE);
    ball->vy *= (1 - AIR_RESISTANCE);
    
    // Move the ball
    ball->x += ball->vx * TIME_STEP;
    ball->y += ball->vy * TIME_STEP;

    // Bounce back from the ground
    if (ball->y >= HEIGHT - 1) {
        ball->y = HEIGHT - 1;
        ball->vy *= -0.7; // energy lost on bounce
    }

    // Bounce back from walls
    if (ball->x >= WIDTH) {
        ball->x = WIDTH - 1;
        ball->vx *= -0.7;
    } else if (ball->x < 0) {
        ball->x = 0;
        ball->vx *= -0.7;
    }
}

void draw_scene(Ball *ball) {
    char screen[HEIGHT][WIDTH + 1];

    // Clear the screen
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            screen[y][x] = ' ';
        }
        screen[y][WIDTH] = '\0';
    }

    // Draw the ball
    int x = (int)ball->x;
    int y = (int)ball->y;
    if (y >= 0 && y < HEIGHT && x >= 0 && x < WIDTH) {
        screen[y][x] = ball->symbol;
    }

    // Print the screen
    printf("\033[H\033[J"); // Clear terminal
    for (int y = 0; y < HEIGHT; ++y) {
        printf("%s\n", screen[y]);
    }
}

int main() {
    Ball ball;
    initialize_ball(&ball, 'O', WIDTH / 2, HEIGHT / 4, 1.5, 0.0);

    while (1) {
        update_ball(&ball);
        draw_scene(&ball);
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}