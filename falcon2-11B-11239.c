//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main()
{
    // Initialize ball position
    int ballX = 100;
    int ballY = 100;

    // Initialize paddle positions
    int paddle1X = 0;
    int paddle1Y = 100;
    int paddle2X = 0;
    int paddle2Y = 100;

    // Initialize ball speed and direction
    int ballSpeedX = 5;
    int ballSpeedY = 5;
    int ballDirection = 1;

    // Initialize game loop counter
    int gameLoopCounter = 0;

    // Game loop
    while (1)
    {
        // Update ball position
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        // Check for collisions with paddles
        if (ballX <= 0 && ballDirection == 1) {
            ballSpeedX = -ballSpeedX;
            ballDirection = -1;
        }
        else if (ballX >= 300 && ballDirection == -1) {
            ballSpeedX = -ballSpeedX;
            ballDirection = 1;
        }
        else if (ballY <= 0 && ballDirection == 1) {
            ballSpeedY = -ballSpeedY;
            ballDirection = -1;
        }
        else if (ballY >= 300 && ballDirection == -1) {
            ballSpeedY = -ballSpeedY;
            ballDirection = 1;
        }

        // Check for collisions with top and bottom walls
        if (ballY <= 0) {
            ballY = 0;
            ballSpeedY = -ballSpeedY;
        }
        if (ballY >= 300) {
            ballY = 300;
            ballSpeedY = -ballSpeedY;
        }

        // Check for collisions with left and right walls
        if (ballX <= 0) {
            ballX = 0;
            ballSpeedX = -ballSpeedX;
        }
        if (ballX >= 300) {
            ballX = 300;
            ballSpeedX = -ballSpeedX;
        }

        // Update paddle positions
        if (gameLoopCounter % 5 == 0) {
            // Move paddle1 up
            if (paddle1Y < 300 && paddle1Y > 0) {
                paddle1Y -= 5;
            }
            // Move paddle2 up
            if (paddle2Y < 300 && paddle2Y > 0) {
                paddle2Y -= 5;
            }
            // Move paddle1 down
            if (paddle1Y > 0 && paddle1Y < 300) {
                paddle1Y += 5;
            }
            // Move paddle2 down
            if (paddle2Y > 0 && paddle2Y < 300) {
                paddle2Y += 5;
            }
        }

        // Check for game over
        if (ballY <= paddle1Y && ballY >= paddle1Y - 10) {
            ballSpeedY = -ballSpeedY;
        }
        if (ballY <= paddle2Y && ballY >= paddle2Y - 10) {
            ballSpeedY = -ballSpeedY;
        }
        if (ballX <= paddle1X && ballX >= paddle1X - 10) {
            ballSpeedX = -ballSpeedX;
        }
        if (ballX <= paddle2X && ballX >= paddle2X - 10) {
            ballSpeedX = -ballSpeedX;
        }

        // Update game loop counter
        gameLoopCounter++;

        // Display game
        printf("Game Loop %d\n", gameLoopCounter);
        printf("Ball X: %d, Y: %d\n", ballX, ballY);
        printf("Paddle1 X: %d, Y: %d\n", paddle1X, paddle1Y);
        printf("Paddle2 X: %d, Y: %d\n", paddle2X, paddle2Y);
        printf("\n");

        // Delay
        usleep(10000);
    }
    return 0;
}