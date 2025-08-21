//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_BALLS 5
#define WIDTH 80
#define HEIGHT 20
#define GRAVITY 0.1

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Ball;

void initializeBalls(Ball balls[]) {
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i].x = rand() % WIDTH;
        balls[i].y = rand() % (HEIGHT / 2); // start in the upper half
        balls[i].vx = (rand() % 100) / 100.0f - 0.5f; // random velocity
        balls[i].vy = (rand() % 100) / 100.0f; // initial upward velocity
    }
}

void updateBalls(Ball balls[]) {
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i].vx = balls[i].vx; // horizontal velocity is constant
        balls[i].vy += GRAVITY; // apply gravity
        balls[i].x += balls[i].vx; // update position
        balls[i].y -= balls[i].vy; // update position
        
        // Bounce off the ground
        if (balls[i].y >= HEIGHT) {
            balls[i].y = HEIGHT;
            balls[i].vy *= -0.8; // lose some energy
        }
        
        // Bounce off the walls
        if (balls[i].x < 0) {
            balls[i].x = 0;
            balls[i].vx *= -1; // reverse direction
        }
        if (balls[i].x >= WIDTH) {
            balls[i].x = WIDTH - 1;
            balls[i].vx *= -1; // reverse direction
        }
    }
}

void drawBalls(Ball balls[]) {
    // Draw a fun little world
    char screen[HEIGHT][WIDTH];
    
    // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }

    // Draw the balls
    for (int i = 0; i < NUM_BALLS; i++) {
        if ((int)balls[i].y >= 0 && (int)balls[i].y < HEIGHT && 
            (int)balls[i].x >= 0 && (int)balls[i].x < WIDTH) {
            screen[(int)balls[i].y][(int)balls[i].x] = 'O';
        }
    }

    // Display the screen
    printf("\033[H\033[J"); // Clear terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed
    Ball balls[NUM_BALLS];
    initializeBalls(balls);

    while (1) {
        updateBalls(balls);
        drawBalls(balls);
        usleep(50000); // Sleep for 0.05 seconds (50 ms)
    }

    return 0;
}