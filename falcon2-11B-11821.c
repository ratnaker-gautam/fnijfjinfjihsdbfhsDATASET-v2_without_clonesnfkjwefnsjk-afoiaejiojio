//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 400
#define HEIGHT 200

int main() {
    int paddleX = (WIDTH / 2) - 10;
    int paddleY = HEIGHT - 20;

    int ballX = (WIDTH / 2) - 10;
    int ballY = HEIGHT / 2;

    int playerScore = 0;
    int opponentScore = 0;

    int ballXChange = 2;
    int ballYChange = 2;

    int paddleChange = 2;

    while (1) {
        int playerMove = -1;
        int opponentMove = -1;

        int playerScoreX = (WIDTH / 2) - 10;
        int playerScoreY = HEIGHT - 20;

        int opponentScoreX = (WIDTH / 2) - 10;
        int opponentScoreY = HEIGHT - 20;

        // Player paddle movement
        if (paddleX > 0) {
            if (paddleX > (WIDTH - 20)) {
                paddleX = (WIDTH - 20);
            } else {
                paddleX--;
            }
        } else {
            if (paddleX < 10) {
                paddleX = 10;
            } else {
                paddleX++;
            }
        }

        // Opponent paddle movement
        if (ballX > 0) {
            if (ballX > (WIDTH - 20)) {
                ballX = (WIDTH - 20);
            } else {
                ballX--;
            }
        } else {
            if (ballX < 10) {
                ballX = 10;
            } else {
                ballX++;
            }
        }

        // Check if ball hits the player paddle
        if ((ballX + 10 >= paddleX) && (ballX + 20 <= paddleX + 20) && (ballY + 10 >= paddleY) && (ballY + 20 <= paddleY + 20)) {
            ballYChange = -ballYChange;
        }

        // Check if ball hits the opponent paddle
        if ((ballX + 10 >= opponentScoreX) && (ballX + 20 <= opponentScoreX + 20) && (ballY + 10 >= opponentScoreY) && (ballY + 20 <= opponentScoreY + 20)) {
            ballXChange = -ballXChange;
        }

        // Check if ball hits the left wall
        if (ballX <= 0) {
            ballXChange = -ballXChange;
        }

        // Check if ball hits the right wall
        if (ballX >= WIDTH - 20) {
            ballXChange = -ballXChange;
        }

        // Check if ball hits the top wall
        if (ballY <= 0) {
            ballYChange = -ballYChange;
        }

        // Check if ball hits the bottom wall
        if (ballY >= HEIGHT - 20) {
            ballYChange = -ballYChange;
        }

        // Move the ball
        ballX += ballXChange;
        ballY += ballYChange;

        // Move the player paddle
        paddleX += paddleChange;

        // Move the opponent paddle
        opponentMove = (rand() % 2) + 1;
        if (opponentMove == 1) {
            opponentScoreX += paddleChange;
        } else {
            opponentScoreX -= paddleChange;
        }

        // Check if the player or the opponent scores
        if ((ballX + 10 >= playerScoreX) && (ballX + 20 <= playerScoreX + 20) && (ballY + 10 >= playerScoreY) && (ballY + 20 <= playerScoreY + 20)) {
            playerScore++;
            printf("Player score: %d\n", playerScore);
        }

        if ((ballX + 10 >= opponentScoreX) && (ballX + 20 <= opponentScoreX + 20) && (ballY + 10 >= opponentScoreY) && (ballY + 20 <= opponentScoreY + 20)) {
            opponentScore++;
            printf("Opponent score: %d\n", opponentScore);
        }

        if (playerScore == 5 || opponentScore == 5) {
            printf("Player wins!\n");
            break;
        }

        if (opponentScore == 5) {
            printf("Opponent wins!\n");
            break;
        }

        printf("Ball: %d, %d\n", ballX, ballY);
        printf("Paddle: %d, %d\n", paddleX, paddleY);
        printf("Player score: %d\n", playerScore);
        printf("Opponent score: %d\n", opponentScore);

        sleep(1);
    }

    return 0;
}