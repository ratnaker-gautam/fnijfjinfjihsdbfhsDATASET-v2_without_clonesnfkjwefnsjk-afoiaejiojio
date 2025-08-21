//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Seed the random number generator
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
    int ballDX = 1;
    int ballDY = -1;

    // Create the paddle
    int paddleX = WIDTH / 2;
    int paddleY = HEIGHT - 1;
    int paddleWidth = 10;

    // Create the bricks
    int bricks[10][4];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 4; j++) {
            bricks[i][j] = 1;
        }
    }

    // Game loop
    while (1) {
        // Move the ball
        ballX += ballDX;
        ballY += ballDY;

        // Check if the ball has hit the left or right wall
        if (ballX <= 0 || ballX >= WIDTH) {
            ballDX *= -1;
        }

        // Check if the ball has hit the top wall
        if (ballY <= 0) {
            ballDY *= -1;
        }

        // Check if the ball has hit the bottom wall
        if (ballY >= HEIGHT) {
            // The player lost, so reset the game
            ballX = WIDTH / 2;
            ballY = HEIGHT - 2;
            ballDX = 1;
            ballDY = -1;
            paddleX = WIDTH / 2;
        }

        // Check if the ball has hit the paddle
        if (ballY == paddleY && ballX >= paddleX && ballX <= paddleX + paddleWidth) {
            ballDY *= -1;
        }

        // Check if the ball has hit a brick
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 4; j++) {
                if (bricks[i][j] && ballX >= i * 8 && ballX <= i * 8 + 7 && ballY >= j * 2 && ballY <= j * 2 + 1) {
                    // The ball hit a brick, so destroy the brick and reverse the ball's direction
                    bricks[i][j] = 0;
                    ballDY *= -1;
                }
            }
        }

        // Draw the game board
        printf("\n");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == ballY && j == ballX) {
                    printf("O");
                } else if (i == paddleY && j >= paddleX && j <= paddleX + paddleWidth) {
                    printf("|");
                } else if (i == 0) {
                    printf("-");
                } else {
                    for (int k = 0; k < 10; k++) {
                        for (int l = 0; l < 4; l++) {
                            if (i == l * 2 + 1 && j == k * 8 + 3 && bricks[k][l]) {
                                printf("=");
                            }
                        }
                    }
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Get input from the player
        char input;
        scanf(" %c", &input);

        // Move the paddle
        if (input == 'a' && paddleX > 0) {
            paddleX--;
        } else if (input == 'd' && paddleX + paddleWidth < WIDTH) {
            paddleX++;
        }
    }

    return 0;
}