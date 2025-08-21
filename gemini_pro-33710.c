//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create the game board
    char board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    // Create the ball
    int ballX = WIDTH / 2;
    int ballY = HEIGHT - 2;
    int ballVX = 1;
    int ballVY = -1;

    // Create the paddle
    int paddleX = WIDTH / 2;
    int paddleWidth = 10;

    // Game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", board[i][j]);
            }
            printf("\n");
        }

        // Update the ball's position
        ballX += ballVX;
        ballY += ballVY;

        // Check for collisions with the walls
        if (ballX <= 0 || ballX >= WIDTH) {
            ballVX = -ballVX;
        }
        if (ballY <= 0) {
            ballVY = -ballVY;
        }

        // Check for collisions with the paddle
        if (ballY == HEIGHT - 1 && ballX >= paddleX && ballX <= paddleX + paddleWidth) {
            ballVY = -ballVY;
        }

        // Check for collisions with the bricks
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (board[i][j] == 'B' && ballX >= j && ballX <= j + 1 && ballY >= i && ballY <= i + 1) {
                    board[i][j] = ' ';
                    ballVY = -ballVY;
                }
            }
        }

        // Draw the ball
        board[ballY][ballX] = 'O';

        // Draw the paddle
        for (int i = 0; i < paddleWidth; i++) {
            board[HEIGHT - 1][paddleX + i] = '=';
        }

        // Sleep for a bit
        usleep(100000);

        // Check for game over
        if (ballY >= HEIGHT) {
            printf("Game over!\n");
            break;
        }

        // Get input from the player
        char input = getchar();
        if (input == 'a') {
            paddleX -= 1;
        } else if (input == 'd') {
            paddleX += 1;
        }

        // Clamp the paddle's position to the screen
        if (paddleX < 0) {
            paddleX = 0;
        } else if (paddleX + paddleWidth >= WIDTH) {
            paddleX = WIDTH - paddleWidth;
        }
    }

    return 0;
}