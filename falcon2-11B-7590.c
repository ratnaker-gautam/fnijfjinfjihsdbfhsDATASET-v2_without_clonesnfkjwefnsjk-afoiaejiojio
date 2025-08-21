//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int score1, score2;
    int leftPaddleX, rightPaddleX;
    int leftPaddleY, rightPaddleY;
    int ballX, ballY;
    int ballSpeedX, ballSpeedY;
    int paddleSpeed;

    // Initialize paddles
    leftPaddleX = 100;
    leftPaddleY = 200;
    rightPaddleX = 600;
    rightPaddleY = 200;

    // Initialize ball
    ballX = 300;
    ballY = 300;
    ballSpeedX = 2;
    ballSpeedY = 2;

    // Initialize score
    score1 = 0;
    score2 = 0;

    // Main loop
    while (1) {
        // Draw background
        printf("Background\n");

        // Draw paddles
        printf("Left paddle: (%d, %d)\n", leftPaddleX, leftPaddleY);
        printf("Right paddle: (%d, %d)\n", rightPaddleX, rightPaddleY);

        // Move paddles
        if (ballX < leftPaddleX + 5 && ballX > leftPaddleX - 5) {
            if (ballY < leftPaddleY + 5 && ballY > leftPaddleY - 5) {
                ballSpeedX *= -1;
            }
        }
        if (ballX < rightPaddleX + 5 && ballX > rightPaddleX - 5) {
            if (ballY < rightPaddleY + 5 && ballY > rightPaddleY - 5) {
                ballSpeedX *= -1;
            }
        }

        // Move ball
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        // Check for collision
        if (ballX < 0 || ballX > 800) {
            ballSpeedX *= -1;
        }
        if (ballY < 0 || ballY > 400) {
            ballSpeedY *= -1;
        }

        // Update score
        if (ballY < leftPaddleY + 5 && ballY > leftPaddleY - 5 && ballX < leftPaddleX + 5 && ballX > leftPaddleX - 5) {
            score1++;
        }
        if (ballY < rightPaddleY + 5 && ballY > rightPaddleY - 5 && ballX < rightPaddleX + 5 && ballX > rightPaddleX - 5) {
            score2++;
        }

        // Draw score
        printf("Score: %d - %d\n", score1, score2);

        // Sleep for 1ms
        sleep(1);
    }

    return 0;
}