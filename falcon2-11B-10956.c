//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int windowWidth = 800;
    int windowHeight = 600;
    int ballRadius = 10;
    int paddleWidth = 80;
    int paddleHeight = 10;
    int paddleSpeed = 5;
    int ballSpeedX = 5;
    int ballSpeedY = 5;
    int score1 = 0;
    int score2 = 0;

    srand(time(0));

    int paddle1x = windowWidth / 2 - paddleWidth / 2;
    int paddle1y = windowHeight - paddleHeight - 10;
    int paddle2x = windowWidth / 2 + paddleWidth / 2;
    int paddle2y = windowHeight - paddleHeight - 10;

    int ballx = windowWidth / 2 - ballRadius;
    int bally = windowHeight / 2 - ballRadius;

    while (1) {
        // Clear the screen
        printf("\033[H\033[J");

        // Draw the paddles
        printf("P1: %d %d\n", paddle1x, paddle1y);
        printf("P2: %d %d\n", paddle2x, paddle2y);

        // Move the paddles based on user input
        if (getch() == 'w') {
            paddle1y -= paddleSpeed;
        }
        if (getch() =='s') {
            paddle1y += paddleSpeed;
        }
        if (getch() == 'Up') {
            paddle2y -= paddleSpeed;
        }
        if (getch() == 'Down') {
            paddle2y += paddleSpeed;
        }

        // Move the ball
        if (ballx >= windowWidth - ballRadius || ballx <= 0) {
            ballSpeedX = -ballSpeedX;
        }
        if (bally >= windowHeight - ballRadius || bally <= 0) {
            ballSpeedY = -ballSpeedY;
        }
        ballx += ballSpeedX;
        bally += ballSpeedY;

        // Check for collisions
        if (ballx >= paddle1x && ballx <= paddle1x + paddleWidth && bally >= paddle1y && bally <= paddle1y + paddleHeight) {
            ballSpeedX = -ballSpeedX;
        }
        if (ballx >= paddle2x && ballx <= paddle2x + paddleWidth && bally >= paddle2y && bally <= paddle2y + paddleHeight) {
            ballSpeedX = -ballSpeedX;
        }

        // Check for a winner
        if (ballx <= 0) {
            score1++;
        } else if (ballx >= windowWidth - ballRadius) {
            score2++;
        }

        // Draw the ball
        printf("Ball: %d %d\n", ballx, bally);

        // Draw the scores
        printf("Score 1: %d\n", score1);
        printf("Score 2: %d\n", score2);

        // Delay for smooth animation
        sleep(1);
    }

    return 0;
}