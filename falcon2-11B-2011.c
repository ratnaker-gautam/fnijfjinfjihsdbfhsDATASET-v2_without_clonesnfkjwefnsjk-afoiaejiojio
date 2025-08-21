//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

int main() {
    int width = 20, height = 20;
    int ballX = width / 2, ballY = height / 2;
    int paddleX = 5, paddleY = height - 10;
    int paddleSpeed = 5;
    int ballSpeedX = 2, ballSpeedY = 2;
    int score = 0;

    while (1) {
        printf("Score: %d\n", score);

        // Update paddle position
        if (ballX < paddleX + 1 && ballX > paddleX - 1) {
            paddleY -= paddleSpeed;
        } else {
            paddleY += paddleSpeed;
        }

        // Move ball
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        // Check collision with walls
        if (ballX < 0 || ballX >= width || ballY < 0 || ballY >= height) {
            ballSpeedX *= -1;
        }

        // Check collision with paddle
        if (ballX > paddleX && ballX < paddleX + 1 && ballY < paddleY + 1 && ballY > paddleY) {
            ballSpeedY *= -1;
        }

        // Check collision with bricks
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (ballX == x && ballY == y) {
                    ballSpeedY *= -1;
                    score++;
                }
            }
        }

        // Update display
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (y == ballY && x == ballX) {
                    printf("X");
                } else if (y == paddleY && x == paddleX) {
                    printf("P");
                } else if (y >= height - 1) {
                    printf(" ");
                } else {
                    printf("#");
                }
            }
            printf("\n");
        }
    }

    // Never get here
    return 0;
}