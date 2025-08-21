//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int screenWidth = 80;
    int screenHeight = 50;
    int ballX = screenWidth / 2;
    int ballY = screenHeight / 2;
    int ballSpeedX = 2;
    int ballSpeedY = 2;
    int paddleX1 = 0;
    int paddleY1 = screenHeight / 2;
    int paddleX2 = screenWidth - 1;
    int paddleY2 = screenHeight / 2;
    int score1 = 0;
    int score2 = 0;
    int aiScore = 0;

    while (1) {
        int key = getchar();

        if (key == 'q') {
            break;
        }

        if (key == 'w') {
            paddleY1++;
        }

        if (key =='s') {
            paddleY1--;
        }

        if (key == 'i') {
            paddleY2++;
        }

        if (key == 'k') {
            paddleY2--;
        }

        // Handle collisions
        if (ballX >= screenWidth - 1) {
            ballSpeedX = -ballSpeedX;
        } else if (ballX <= 0) {
            ballSpeedX = -ballSpeedX;
        }

        if (ballY <= 0) {
            ballSpeedY = -ballSpeedY;
            ballX = screenWidth / 2;
            ballY = screenHeight / 2;
        }

        if (ballY >= screenHeight - 1) {
            ballSpeedY = -ballSpeedY;
        }

        if (ballY > paddleY1 && ballY < paddleY1 + 1 && ballX >= paddleX1 && ballX < paddleX1 + 1) {
            ballSpeedY = -ballSpeedY;
        }

        if (ballY > paddleY2 && ballY < paddleY2 + 1 && ballX >= paddleX2 && ballX < paddleX2 + 1) {
            ballSpeedY = -ballSpeedY;
        }

        // Update AI paddle
        if (ballY > paddleY1 && ballY < paddleY1 + 1 && ballX >= paddleX1 && ballX < paddleX1 + 1) {
            aiScore++;
            ballSpeedY = -ballSpeedY;
        }

        if (ballY > paddleY2 && ballY < paddleY2 + 1 && ballX >= paddleX2 && ballX < paddleX2 + 1) {
            aiScore--;
            ballSpeedY = -ballSpeedY;
        }

        // Update scores
        if (ballY < 0) {
            score1++;
        }

        if (ballY > screenHeight - 1) {
            score2++;
        }

        // Update AI score
        if (aiScore == 3) {
            score2++;
            aiScore = 0;
        } else if (aiScore == -3) {
            score1++;
            aiScore = 0;
        }

        // Draw the screen
        printf(" ");
        for (int i = 0; i < screenWidth; i++) {
            if (i == ballX && i == ballY) {
                printf("B");
            } else if (i == paddleX1 && i == paddleY1) {
                printf("P1");
            } else if (i == paddleX2 && i == paddleY2) {
                printf("P2");
            } else if (i == score1) {
                printf("S1");
            } else if (i == score2) {
                printf("S2");
            } else {
                printf(" ");
            }
        }
        printf("\n");

        // Move the ball
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        printf("Ball: (%d, %d)\n", ballX, ballY);
        printf("Paddle 1: (%d, %d)\n", paddleX1, paddleY1);
        printf("Paddle 2: (%d, %d)\n", paddleX2, paddleY2);
        printf("Score 1: %d\n", score1);
        printf("Score 2: %d\n", score2);
    }

    return 0;
}