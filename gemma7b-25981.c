//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x, y;
} Ball;

Ball balls[BALL_SIZE];

void drawBoard() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            int isBallThere = 0;
            for (int i = 0; i < BALL_SIZE; i++) {
                if (balls[i].x == x && balls[i].y == y) {
                    isBallThere = 1;
                }
            }
            if (isBallThere) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveBall(int direction) {
    switch (direction) {
        case 0:
            balls[0].x--;
            break;
        case 1:
            balls[0].x++;
            break;
        case 2:
            balls[0].y--;
            break;
        case 3:
            balls[0].y++;
            break;
    }
}

int main() {
    // Initialize the balls
    balls[0].x = 2;
    balls[0].y = 2;
    balls[1].x = 3;
    balls[1].y = 2;

    // Game loop
    int gameRunning = 1;
    while (gameRunning) {
        drawBoard();

        // Get the direction of the ball
        int direction = rand() % 4;

        // Move the ball
        moveBall(direction);

        // Check if the ball has reached the border
        if (balls[0].x < 0 || balls[0].x >= BOARD_SIZE - 1) {
            direction = (direction + 1) % 4;
            balls[0].x *= -1;
        }
        if (balls[0].y < 0 || balls[0].y >= BOARD_SIZE - 1) {
            direction = (direction + 1) % 4;
            balls[0].y *= -1;
        }

        // Check if the ball has collided with another ball
        for (int i = 1; i < BALL_SIZE; i++) {
            if (balls[0].x == balls[i].x && balls[0].y == balls[i].y) {
                direction = (direction + 1) % 4;
                balls[0].x *= -1;
                balls[0].y *= -1;
            }
        }

        // Check if the ball has reached the goal
        if (balls[0].x == BOARD_SIZE - 1 && balls[0].y == 0) {
            gameRunning = 0;
        }
    }

    drawBoard();

    return 0;
}