//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants and variables
const int WIDTH = 800;
const int HEIGHT = 600;
const int GRAVITY = 9.8;
const int BALL_RADIUS = 20;
const int PADDLE_WIDTH = 100;
const int PADDLE_HEIGHT = 50;
const int PADDLE_SPEED = 5;

// Structure to hold ball and paddle information
typedef struct {
    int x;
    int y;
    int radius;
} Ball;

// Structure to hold paddle information
typedef struct {
    int x;
    int y;
    int width;
    int height;
    int speed;
} Paddle;

// Function to initialize ball and paddle
void initBallAndPaddle(Ball *ball, Paddle *paddle) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->radius = BALL_RADIUS;

    paddle->x = WIDTH / 2;
    paddle->y = HEIGHT / 2;
    paddle->width = PADDLE_WIDTH;
    paddle->height = PADDLE_HEIGHT;
    paddle->speed = PADDLE_SPEED;
}

// Function to update ball and paddle positions
void updateBallAndPaddle(Ball *ball, Paddle *paddle) {
    // Update ball position based on gravity and paddle movement
    ball->y += GRAVITY;
    if (ball->y > HEIGHT) {
        ball->y = HEIGHT;
    }
    if (paddle->x > ball->x && paddle->y == ball->y) {
        ball->x += paddle->speed;
    }

    // Update paddle position based on user input
    if (paddle->x > WIDTH / 2) {
        paddle->x -= paddle->speed;
    } else if (paddle->x < WIDTH / 2) {
        paddle->x += paddle->speed;
    }
}

// Function to draw ball and paddle
void drawBallAndPaddle(Ball *ball, Paddle *paddle) {
    // Draw ball
    printf(".");
    for (int i = 0; i < ball->radius; i++) {
        printf(" ");
    }
    printf("\n");

    // Draw paddle
    printf("Paddle: ");
    for (int i = 0; i < paddle->width; i++) {
        printf("-");
    }
    printf("\n");
}

int main() {
    // Initialize ball and paddle
    Ball ball;
    Paddle paddle;
    initBallAndPaddle(&ball, &paddle);

    // Main game loop
    while (1) {
        // Update ball and paddle positions
        updateBallAndPaddle(&ball, &paddle);

        // Draw ball and paddle
        drawBallAndPaddle(&ball, &paddle);

        // Check for user input to end game
        if (getchar() == 'q') {
            break;
        }
    }

    return 0;
}