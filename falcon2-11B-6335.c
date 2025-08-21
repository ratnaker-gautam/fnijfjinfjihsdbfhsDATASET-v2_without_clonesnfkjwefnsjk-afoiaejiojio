//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int ballX, ballY, paddleX, paddleY, ballSpeedX, ballSpeedY, scoreX, scoreY;
    int opponentPaddleX, opponentPaddleY, opponentBallSpeedX, opponentBallSpeedY;
    int playerScore, opponentScore;

    srand(time(NULL));

    printf("Welcome to Pong Game!\n");
    printf("Player vs AI\n");

    // Initialize ball position
    ballX = 200;
    ballY = 200;

    // Initialize paddle position
    paddleX = 0;
    paddleY = 200;

    // Initialize ball speed
    ballSpeedX = rand() % 3 - 1;
    ballSpeedY = rand() % 3 - 1;

    // Initialize AI paddle position
    opponentPaddleX = (rand() % (400 - 150)) + 150;
    opponentPaddleY = 200;

    // Initialize AI ball speed
    opponentBallSpeedX = rand() % 3 - 1;
    opponentBallSpeedY = rand() % 3 - 1;

    // Initialize scores
    playerScore = 0;
    opponentScore = 0;

    // Game loop
    while (1) {
        // Player paddle movement
        if (paddleX > 0) {
            paddleX--;
        } else if (paddleX < 400) {
            paddleX++;
        }

        // AI paddle movement
        if (opponentPaddleX > 0) {
            opponentPaddleX--;
        } else if (opponentPaddleX < 400) {
            opponentPaddleX++;
        }

        // Move ball
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        // Check for collision with paddle
        if (ballY <= paddleY && ballY >= paddleY - 15) {
            if (ballX < paddleX && ballSpeedX < 0) {
                ballSpeedX = -ballSpeedX;
            } else if (ballX > paddleX && ballSpeedX > 0) {
                ballSpeedX = -ballSpeedX;
            }
        }

        // Check for collision with bottom/top wall
        if (ballY <= 0) {
            ballSpeedY = -ballSpeedY;
        } else if (ballY >= 400) {
            ballSpeedY = -ballSpeedY;
        }

        // Check for collision with opponent paddle
        if (ballX <= opponentPaddleX + 15 && ballX >= opponentPaddleX - 15) {
            if (ballY <= opponentPaddleY + 15 && ballY >= opponentPaddleY - 15) {
                if (ballSpeedX < 0) {
                    ballSpeedX = -ballSpeedX;
                } else if (ballSpeedX > 0) {
                    ballSpeedX = -ballSpeedX;
                }
            }
        }

        // Check for collision with left/right wall
        if (ballX <= 0) {
            ballSpeedX = -ballSpeedX;
        } else if (ballX >= 400) {
            ballSpeedX = -ballSpeedX;
        }

        // Check for game over
        if (ballX <= 0) {
            playerScore++;
            printf("Player Score: %d\n", playerScore);
            printf("Opponent Score: %d\n", opponentScore);
            if (playerScore == 5) {
                printf("Player Wins!\n");
                break;
            }
        } else if (ballX >= 400) {
            opponentScore++;
            printf("Player Score: %d\n", playerScore);
            printf("Opponent Score: %d\n", opponentScore);
            if (opponentScore == 5) {
                printf("Opponent Wins!\n");
                break;
            }
        }

        // Update paddle and ball position
        printf("Ball X: %d, Y: %d\n", ballX, ballY);
        printf("Paddle X: %d, Y: %d\n", paddleX, paddleY);
        printf("Opponent Paddle X: %d, Y: %d\n", opponentPaddleX, opponentPaddleY);
        printf("Opponent Ball X: %d, Y: %d\n", ballX, ballY);
        printf("\n");

        // Delay
        sleep(0.5);
    }

    return 0;
}