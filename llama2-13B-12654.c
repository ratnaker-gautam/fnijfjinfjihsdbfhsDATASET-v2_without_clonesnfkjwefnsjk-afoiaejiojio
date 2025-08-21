//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 100

// Struct to represent a ball
typedef struct {
    float x, y;
    int color; // Red, Blue, or Green
} Ball;

// Function to simulate a ball's movement
void simulateBall(Ball *ball) {
    float newX, newY;
    int direction = (rand() % 2) ? 1 : -1;
    float speed = 2 + (rand() % 4) * 2;

    // Update position based on direction and speed
    newX = ball->x + direction * speed;
    newY = ball->y + direction * speed;

    // Check for bounds
    if (newX < 0) {
        newX = 0;
    } else if (newX >= WORLD_SIZE) {
        newX = WORLD_SIZE - 1;
    }

    if (newY < 0) {
        newY = 0;
    } else if (newY >= WORLD_SIZE) {
        newY = WORLD_SIZE - 1;
    }

    // Apply gravity
    newX += GRAVITY * speed;
    newY += GRAVITY * speed;

    // Update ball's position
    ball->x = newX;
    ball->y = newY;
}

// Function to draw the balls
void drawBalls(Ball *balls, int numBalls) {
    for (int i = 0; i < numBalls; i++) {
        printf("(\\033[38;5;%d;%d)", balls[i].color, balls[i].x, balls[i].y);
    }
}

int main() {
    // Create an array of balls
    Ball balls[10];
    for (int i = 0; i < 10; i++) {
        balls[i].x = (rand() % WORLD_SIZE) * 2 - WORLD_SIZE / 2;
        balls[i].y = (rand() % WORLD_SIZE) * 2 - WORLD_SIZE / 2;
        balls[i].color = (rand() % 3) ? 1 : 2; // Red, Blue, or Green
    }

    // Simulate the balls for 1000 steps
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 10; j++) {
            simulateBall(&balls[j]);
        }
    }

    // Draw the balls
    drawBalls(balls, 10);

    return 0;
}