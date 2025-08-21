//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    char grid[HEIGHT][WIDTH];
    int ballX, ballY, ballVX, ballVY;
    int paddle1Y, paddle2Y;
    int score1, score2;

    // Initialize game state
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = ' ';
        }
    }

    ballX = WIDTH / 2;
    ballY = HEIGHT / 2;
    ballVX = 1;
    ballVY = 1;

    paddle1Y = HEIGHT / 2 - 2;
    paddle2Y = HEIGHT / 2 - 2;

    score1 = 0;
    score2 = 0;

    // Main game loop
    while (1) {
        // Clear screen
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf(" ");
            }
            printf("\n");
        }

        // Draw grid
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == 0 || x == WIDTH - 1) {
                    grid[y][x] = '|';
                } else if (y == 0 || y == HEIGHT - 1) {
                    grid[y][x] = '-';
                } else if (x == ballX && y == ballY) {
                    grid[y][x] = 'O';
                } else if (x == 0 && y >= paddle1Y && y < paddle1Y + 4) {
                    grid[y][x] = '|';
                } else if (x == WIDTH - 1 && y >= paddle2Y && y < paddle2Y + 4) {
                    grid[y][x] = '|';
                }
            }
        }

        // Print grid
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                printf("%c", grid[y][x]);
            }
            printf("\n");
        }

        // Update ball position
        ballX += ballVX;
        ballY += ballVY;

        // Check for collisions with walls
        if (ballX == 0 || ballX == WIDTH - 1) {
            ballVX = -ballVX;
        }

        if (ballY == 0 || ballY == HEIGHT - 1) {
            ballVY = -ballVY;
        }

        // Check for collisions with paddles
        if (ballX == 0 && ballY >= paddle1Y && ballY < paddle1Y + 4) {
            ballVX = -ballVX;
        }

        if (ballX == WIDTH - 1 && ballY >= paddle2Y && ballY < paddle2Y + 4) {
            ballVX = -ballVX;
        }

        // Check for goal
        if (ballX == 0) {
            score2++;
            ballX = WIDTH / 2;
            ballY = HEIGHT / 2;
            ballVX = 1;
            ballVY = 1;
        }

        if (ballX == WIDTH - 1) {
            score1++;
            ballX = WIDTH / 2;
            ballY = HEIGHT / 2;
            ballVX = -1;
            ballVY = 1;
        }

        // Update paddle positions
        paddle1Y = ballY - 2;
        paddle2Y = ballY - 2;

        // Sleep for a bit
        system("sleep 0.01");
    }

    return 0;
}