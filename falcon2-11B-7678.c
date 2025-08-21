//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

int main() {
    // Define constants
    const int SCREEN_WIDTH = 800;
    const int SCREEN_HEIGHT = 600;
    const int BALL_RADIUS = 10;
    const int PADDLE_WIDTH = 50;
    const int PADDLE_HEIGHT = 100;
    const int PADDLE_SPEED = 5;
    const int BALL_SPEED = 5;

    // Initialize random number generator
    srand(time(NULL));

    // Initialize game state
    int ballX = (SCREEN_WIDTH - BALL_RADIUS) / 2;
    int ballY = (SCREEN_HEIGHT - BALL_RADIUS) / 2;
    int paddleAX = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
    int paddleAY = SCREEN_HEIGHT - PADDLE_HEIGHT - PADDLE_SPEED;
    int paddleBX = SCREEN_WIDTH - PADDLE_WIDTH - PADDLE_SPEED;
    int paddleBY = SCREEN_HEIGHT / 2 - PADDLE_HEIGHT / 2;

    // Main game loop
    while (1) {
        // Clear the screen
        printf("\033[H");

        // Update ball position
        ballX += BALL_SPEED * cos(ballY * 3.14159 / 180);
        ballY += BALL_SPEED * sin(ballY * 3.14159 / 180);

        // Update paddle A position
        if (ballX > paddleAX + PADDLE_WIDTH || ballX < paddleAX) {
            paddleAY += PADDLE_SPEED;
        }

        // Update paddle B position
        if (ballX > paddleBX - PADDLE_WIDTH || ballX < paddleBX) {
            paddleBY += PADDLE_SPEED;
        }

        // Check for ball collision with paddles
        if (ballX > paddleAX && ballX < paddleAX + PADDLE_WIDTH && ballY > paddleAY && ballY < paddleAY + PADDLE_HEIGHT) {
            ballY = -ballY;
        }
        if (ballX > paddleBX && ballX < paddleBX + PADDLE_WIDTH && ballY > paddleBY && ballY < paddleBY + PADDLE_HEIGHT) {
            ballY = -ballY;
        }

        // Check for ball collision with boundaries
        if (ballX < -BALL_RADIUS || ballX > SCREEN_WIDTH + BALL_RADIUS || ballY < -BALL_RADIUS || ballY > SCREEN_HEIGHT + BALL_RADIUS) {
            ballX = -ballX;
            ballY = -ballY;
        }

        // Draw game state
        printf("Ball X: %d Y: %d\n", ballX, ballY);
        printf("Paddle A X: %d Y: %d\n", paddleAX, paddleAY);
        printf("Paddle B X: %d Y: %d\n", paddleBX, paddleBY);

        // Update the screen
        printf("\033[2J");
        printf("\033[1;1H");
    }
    return 0;
}