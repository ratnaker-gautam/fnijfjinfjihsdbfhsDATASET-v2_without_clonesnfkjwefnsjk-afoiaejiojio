//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

int main(int argc, char** argv) {
    srand(time(NULL));

    int paddleX = WIDTH / 2;
    int paddleY = HEIGHT - 40;
    int ballX = WIDTH / 2;
    int ballY = HEIGHT / 2;
    int ballVelX = 2;
    int ballVelY = 2;

    int paddleVelX = 0;
    int paddleVelY = 0;

    int leftPaddle = 0;
    int rightPaddle = 0;

    int leftScore = 0;
    int rightScore = 0;

    int player1Score = 0;
    int player2Score = 0;

    int player1Wins = 0;
    int player2Wins = 0;

    while (1) {
        while (1) {
            if (ballX < 0 || ballX > WIDTH || ballY < 0 || ballY > HEIGHT) {
                ballVelX = -ballVelX;
                ballVelY = -ballVelY;
            }

            if (ballX == paddleX && ballY == paddleY) {
                ballVelX = -ballVelX;
                ballVelY = -ballVelY;
                ballY = paddleY - 1;
            }

            ballX += ballVelX;
            ballY += ballVelY;

            if (ballX > WIDTH) {
                player2Score++;
                player2Wins++;
                ballX = WIDTH - 10;
                ballY = HEIGHT / 2;
            } else if (ballX < 0) {
                player1Score++;
                player1Wins++;
                ballX = 10;
                ballY = HEIGHT / 2;
            }

            if (ballY > HEIGHT - 10 || ballY < 10) {
                ballVelY = -ballVelY;
            }

            if (ballY == paddleY && ballX < paddleX + 10) {
                ballVelX = -ballVelX;
            } else if (ballY == paddleY && ballX > paddleX - 10) {
                ballVelX = -ballVelX;
            }

            if (paddleVelY == 0) {
                if (paddleY > 0) {
                    paddleVelY = -1;
                } else if (paddleY < HEIGHT - 40) {
                    paddleVelY = 1;
                }
            }

            if (paddleVelX == 0) {
                if (paddleX < WIDTH - 40) {
                    paddleVelX = 1;
                } else if (paddleX > 0) {
                    paddleVelX = -1;
                }
            }

            paddleY += paddleVelY;
            paddleX += paddleVelX;

            if (paddleY > HEIGHT - 10 || paddleY < 10) {
                paddleVelY = -paddleVelY;
            }

            if (paddleX < 0) {
                paddleX = 0;
            } else if (paddleX > WIDTH - 40) {
                paddleX = WIDTH - 40;
            }

            if (ballX == paddleX && ballY == paddleY) {
                ballVelX = -ballVelX;
                ballVelY = -ballVelY;
                ballY = paddleY - 1;
            }

            if (ballX == leftPaddle && ballY == leftPaddle) {
                ballVelX = -ballVelX;
                ballVelY = -ballVelY;
                ballY = leftPaddle - 1;
            }

            if (ballX == rightPaddle && ballY == rightPaddle) {
                ballVelX = -ballVelX;
                ballVelY = -ballVelY;
                ballY = rightPaddle - 1;
            }

            if (player1Score == 10) {
                printf("Player 1 wins!\n");
                exit(0);
            } else if (player2Score == 10) {
                printf("Player 2 wins!\n");
                exit(0);
            }

            printf("Player 1: %d\n", player1Score);
            printf("Player 2: %d\n", player2Score);
            printf("Ball X: %d\n", ballX);
            printf("Ball Y: %d\n", ballY);
            printf("Paddle X: %d\n", paddleX);
            printf("Paddle Y: %d\n", paddleY);
            printf("Left paddle: %d\n", leftPaddle);
            printf("Right paddle: %d\n", rightPaddle);

            if (getchar() == '\n') {
                break;
            }
        }

        printf("Player 1: %d\n", player1Score);
        printf("Player 2: %d\n", player2Score);
        printf("Ball X: %d\n", ballX);
        printf("Ball Y: %d\n", ballY);
        printf("Paddle X: %d\n", paddleX);
        printf("Paddle Y: %d\n", paddleY);
        printf("Left paddle: %d\n", leftPaddle);
        printf("Right paddle: %d\n", rightPaddle);

        if (getchar() == '\n') {
            break;
        }
    }

    return 0;
}