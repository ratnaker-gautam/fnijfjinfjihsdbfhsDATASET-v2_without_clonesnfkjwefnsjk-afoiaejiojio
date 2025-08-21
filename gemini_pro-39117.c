//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create the game board
    int board[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            board[i][j] = 0;
        }
    }

    // Create the ball
    int ballX = WIDTH / 2;
    int ballY = HEIGHT / 2;
    int ballDX = 1;
    int ballDY = 1;

    // Create the paddle
    int paddleX = WIDTH / 2;
    int paddleWidth = 10;

    // Main game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the game board
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (board[i][j] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Draw the ball
        printf("Ball: %d, %d\n", ballX, ballY);

        // Draw the paddle
        for (int i = paddleX - paddleWidth / 2; i <= paddleX + paddleWidth / 2; i++) {
            printf("-");
        }
        printf("\n");

        // Update the ball's position
        ballX += ballDX;
        ballY += ballDY;

        // Check if the ball has hit the left or right wall
        if (ballX <= 0 || ballX >= WIDTH) {
            ballDX = -ballDX;
        }

        // Check if the ball has hit the top wall
        if (ballY <= 0) {
            ballDY = -ballDY;
        }

        // Check if the ball has hit the bottom wall
        if (ballY == HEIGHT - 1) {
            if (ballX >= paddleX - paddleWidth / 2 && ballX <= paddleX + paddleWidth / 2) {
                ballDY = -ballDY;
            } else {
                printf("Game over!\n");
                break;
            }
        }

        // Check if the ball has hit a brick
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (board[i][j] == 1 && ballX >= i && ballX <= i + 1 && ballY >= j && ballY <= j + 1) {
                    board[i][j] = 0;
                    ballDX = -ballDX;
                    ballDY = -ballDY;
                }
            }
        }

        // Update the paddle's position
        paddleX = ballX;
    }

    return 0;
}