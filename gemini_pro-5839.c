//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH  70
#define HEIGHT 25

int main() {
    // Initialize the game board
    char board[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            board[y][x] = ' ';
        }
    }

    // Initialize the ball
    int ballX = WIDTH / 2;
    int ballY = HEIGHT - 2;
    int ballDX = 1;
    int ballDY = -1;

    // Initialize the paddle
    int paddleX = WIDTH / 2;
    int paddleWidth = 10;

    // Initialize the bricks
    int numBricks = 100;
    int bricks[numBricks][2];
    for (int i = 0; i < numBricks; i++) {
        bricks[i][0] = rand() % WIDTH;
        bricks[i][1] = rand() % 10;
    }

    // Main game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Draw the game board
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", board[y][x]);
            }
            printf("\n");
        }

        // Update the ball's position
        ballX += ballDX;
        ballY += ballDY;

        // Check for collisions with the walls
        if (ballX < 0 || ballX >= WIDTH) {
            ballDX = -ballDX;
        }
        if (ballY < 0) {
            ballDY = -ballDY;
        }
        if (ballY >= HEIGHT) {
            break;
        }

        // Check for collisions with the paddle
        if (ballY == HEIGHT - 1 && ballX >= paddleX && ballX < paddleX + paddleWidth) {
            ballDY = -ballDY;
        }

        // Check for collisions with the bricks
        for (int i = 0; i < numBricks; i++) {
            if (ballX >= bricks[i][0] && ballX < bricks[i][0] + 10 && ballY >= bricks[i][1] && ballY < bricks[i][1] + 10) {
                ballDY = -ballDY;
                bricks[i][0] = -1;
                bricks[i][1] = -1;
                numBricks--;
            }
        }

        // Update the paddle's position
        paddleX = fmin(fmax(paddleX, 0), WIDTH - paddleWidth);

        // Draw the ball
        board[ballY][ballX] = 'O';

        // Draw the paddle
        for (int x = paddleX; x < paddleX + paddleWidth; x++) {
            board[HEIGHT - 1][x] = '=';
        }

        // Draw the bricks
        for (int i = 0; i < numBricks; i++) {
            if (bricks[i][0] != -1 && bricks[i][1] != -1) {
                board[bricks[i][1]][bricks[i][0]] = '#';
            }
        }

        // Sleep for a bit
        usleep(10000);
    }

    // Game over
    printf("Game over!\n");

    return 0;
}