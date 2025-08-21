//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Sherlock Holmes AI
int sherlock(int ballX, int ballY, int paddleX, int paddleY) {
    // Deduce the ball's trajectory
    int dx = ballX - paddleX;
    int dy = ballY - paddleY;

    // Determine the optimal paddle position
    int paddleIntercept = ballY + (dx * (paddleY - ballY) / dy);
    if (paddleIntercept < 0) {
        return 0;
    } else if (paddleIntercept > 400) {
        return 400;
    } else {
        return paddleIntercept;
    }
}

int main() {
    // Initialize the game
    int ballX = 200;
    int ballY = 200;
    int paddleX = 10;
    int paddleY = 200;
    int ballDX = 5;
    int ballDY = 3;

    // Seed the random number generator
    srand(time(NULL));

    // Main game loop
    while (1) {
        // Clear the screen
        system("cls");

        // Draw the game board
        for (int i = 0; i < 401; i++) {
            printf("-");
        }
        printf("\n");
        for (int i = 0; i < 400; i++) {
            for (int j = 0; j < 401; j++) {
                if (j == ballX && i == ballY) {
                    printf("O");
                } else if (j == paddleX && (i >= paddleY && i < paddleY + 10)) {
                    printf("|");
                } else if (i == 0 || i == 400 || j == 0 || j == 400) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Move the ball
        ballX += ballDX;
        ballY += ballDY;

        // Handle ball collisions with the paddle
        if (ballX <= paddleX + 1 && ballY >= paddleY && ballY <= paddleY + 10) {
            ballDX = -ballDX;
        }

        // Handle ball collisions with the walls
        if (ballX <= 0 || ballX >= 400) {
            ballDX = -ballDX;
        }
        if (ballY <= 0 || ballY >= 400) {
            ballDY = -ballDY;
        }

        // Move the paddle
        paddleY = sherlock(ballX, ballY, paddleX, paddleY);

        // Check for game over
        if (ballX <= 0) {
            printf("Game over! Watson, it was a good game.\n");
            break;
        }
    }

    return 0;
}