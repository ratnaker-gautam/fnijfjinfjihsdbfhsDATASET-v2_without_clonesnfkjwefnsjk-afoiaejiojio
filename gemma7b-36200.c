//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 20

// Player 1 (left) paddle
int p1x = 0;
int p1y = HEIGHT / 2 - 1;

// Player 2 (right) paddle
int p2x = WIDTH - 1;
int p2y = HEIGHT / 2 - 1;

// Ball position
int ballx = WIDTH / 2;
int ballY = HEIGHT / 2;

// Ball speed
int balldx = 1;
int balldy = 1;

// AI opponent
int aiY = HEIGHT / 2 - 1;

// Game loop flag
int gameLoop = 1;

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ballx && y == ballY) {
                printf("O");
            } else if (x == p1x && y == p1y) {
                printf("P");
            } else if (x == p2x && y == p2y) {
                printf("Q");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update() {
    // Ball movement
    ballx += balldx * 0.05;
    ballY += balldy * 0.05;

    // AI opponent movement
    if (ballY > aiY) {
        aiY++;
    } else if (ballY < aiY) {
        aiY--;
    }

    // Boundary checks
    if (ballx < 0) {
        balldx *= -1;
    } else if (ballx > WIDTH - 1) {
        balldx *= -1;
    }

    if (ballY < 0) {
        balldy *= -1;
    } else if (ballY > HEIGHT - 1) {
        gameLoop = 0;
    }

    // Paddle movement
    if (p1y < 0) {
        p1y = 0;
    } else if (p1y > HEIGHT - 1) {
        p1y = HEIGHT - 1;
    }

    if (p2y < 0) {
        p2y = 0;
    } else if (p2y > HEIGHT - 1) {
        p2y = HEIGHT - 1;
    }
}

int main() {
    while (gameLoop) {
        update();
        draw();
    }

    return 0;
}