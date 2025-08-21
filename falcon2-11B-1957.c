//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265359

int main() {
    int width, height, x, y, score;
    srand(time(NULL));
    width = 640;
    height = 480;

    printf("Shocked Breakout Game Clone - Shocked\n");
    printf("Controls: Left/Right Arrow Keys to move paddle, Up Arrow Key to bounce ball\n");
    printf("Press any key to start\n");
    getchar();

    int ballX = width/2;
    int ballY = height/2;
    int ballSpeed = 4;

    int paddleX = 10;
    int paddleY = height/2;
    int paddleSpeed = 4;

    int bricksX[10] = { 30, 60, 90, 120, 150, 180, 210, 240, 270, 300 };
    int bricksY[10] = { 30, 40, 50, 60, 70, 80, 90, 100, 110, 120 };

    int ballXChange = ballSpeed;
    int ballYChange = ballSpeed;
    int paddleXChange = paddleSpeed;
    int paddleYChange = paddleSpeed;
    int bricksHitCount = 0;
    int gameOver = 0;
    int win = 0;
    int lastScore = 0;

    while (1) {
        score = 0;

        for (int i = 0; i < 10; i++) {
            if (ballY < 0 || ballY > height - 1 || ballX < 0 || ballX > width - 1) {
                ballX = width / 2;
                ballY = height / 2;
                ballSpeed = 4;
                ballXChange = ballSpeed;
                ballYChange = ballSpeed;
            } else if (ballX >= bricksX[i] && ballX <= bricksX[i] + 16 && ballY >= bricksY[i] && ballY <= bricksY[i] + 16) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
                bricksHitCount++;
            } else if (ballX < paddleX && ballY >= paddleY && ballY <= paddleY + 16) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else if (ballX > width - paddleX && ballY >= paddleY && ballY <= paddleY + 16) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else if (ballX > width - paddleX && ballY < paddleY - 16 && ballY > paddleY - 32) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else if (ballX < paddleX && ballY < paddleY - 16 && ballY > paddleY - 32) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else if (ballY < 0 || ballY > height - 1 || ballX < 0 || ballX > width - 1) {
                ballX = width / 2;
                ballY = height / 2;
                ballSpeed = 4;
                ballXChange = ballSpeed;
                ballYChange = ballSpeed;
            } else if (ballX >= bricksX[i] && ballX <= bricksX[i] + 16 && ballY >= bricksY[i] && ballY <= bricksY[i] + 16) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
                bricksHitCount++;
            } else if (ballX < paddleX && ballY >= paddleY && ballY <= paddleY + 16) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else if (ballX > width - paddleX && ballY >= paddleY && ballY <= paddleY + 16) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else if (ballX > width - paddleX && ballY < paddleY - 16 && ballY > paddleY - 32) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else if (ballX < paddleX && ballY < paddleY - 16 && ballY > paddleY - 32) {
                ballXChange = -ballXChange;
                ballYChange = -ballYChange;
            } else {
                ballXChange = ballSpeed;
                ballYChange = ballSpeed;
            }
            ballX += ballXChange;
            ballY += ballYChange;
        }
        printf("Score: %d\n", score);
        fflush(stdout);
        sleep(1);
        if (bricksHitCount == 10) {
            gameOver = 1;
            printf("Congratulations, you win!\n");
            fflush(stdout);
            sleep(1);
            break;
        }
        if (gameOver == 1) {
            win = 1;
            break;
        }
        if (score < lastScore) {
            lastScore = score;
            printf("Sorry, you lose!\n");
            fflush(stdout);
            sleep(1);
            break;
        }
        if (win == 1) {
            printf("You win!\n");
            fflush(stdout);
            sleep(1);
            break;
        }
    }
    return 0;
}