//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define SPEED 5
#define BALL_RADIUS 10
#define PADDLE_WIDTH 50
#define PADDLE_HEIGHT 150
#define PADDLE_MARGIN 10

int main() {
    // Initialize the game
    srand(time(NULL));
    printf("Welcome to the Pong Game with AI Opponent!\n");
    printf("Press any key to start the game.\n");
    getchar();

    // Create the paddle and ball objects
    int paddle1X = (WIDTH - PADDLE_WIDTH) / 2;
    int paddle1Y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    int paddle2X = paddle1X - PADDLE_WIDTH;
    int paddle2Y = paddle1Y - PADDLE_HEIGHT / 2;
    int ballX = (WIDTH / 2) - (BALL_RADIUS / 2);
    int ballY = (HEIGHT / 2) - (BALL_RADIUS / 2);

    // Set the initial direction of the ball
    ballX += 1;

    // Main game loop
    while (1) {
        // Update the position of the paddle and ball objects
        paddle1X = paddle1X - SPEED;
        paddle2X = paddle2X + SPEED;
        ballX = ballX + SPEED;
        ballY = ballY + SPEED;

        // Check for collisions between the paddle and ball objects
        if (ballX <= BALL_RADIUS + PADDLE_WIDTH && ballX >= BALL_RADIUS - PADDLE_WIDTH && ballY >= paddle1Y && ballY <= paddle1Y + PADDLE_HEIGHT) {
            ballX = (WIDTH / 2) - (BALL_RADIUS / 2);
            ballY = (HEIGHT / 2) - (BALL_RADIUS / 2);
            ballX += 1;
        }
        if (ballX <= BALL_RADIUS + PADDLE_WIDTH && ballX >= BALL_RADIUS - PADDLE_WIDTH && ballY >= paddle2Y && ballY <= paddle2Y + PADDLE_HEIGHT) {
            ballX = (WIDTH / 2) - (BALL_RADIUS / 2);
            ballY = (HEIGHT / 2) - (BALL_RADIUS / 2);
            ballX -= 1;
        }

        // Update the position of the ball based on the current direction
        if (ballX <= BALL_RADIUS + PADDLE_WIDTH && ballX >= BALL_RADIUS - PADDLE_WIDTH && ballY <= HEIGHT - BALL_RADIUS && ballY >= BALL_RADIUS) {
            ballX = (WIDTH / 2) - (BALL_RADIUS / 2);
            ballY = (HEIGHT / 2) - (BALL_RADIUS / 2);
            ballX -= 1;
        }

        // Check if the ball has crossed the bottom of the screen
        if (ballY <= BALL_RADIUS) {
            printf("Player 1 wins!\n");
            break;
        }

        // Check if the ball has crossed the top of the screen
        if (ballY >= HEIGHT - BALL_RADIUS) {
            printf("Player 2 wins!\n");
            break;
        }

        // Draw the game objects on the screen
        printf("Paddle 1: %d, %d\n", paddle1X, paddle1Y);
        printf("Paddle 2: %d, %d\n", paddle2X, paddle2Y);
        printf("Ball: %d, %d\n", ballX, ballY);

        // Update the screen
        printf("\n");
    }

    // Clean up and exit the program
    printf("Thank you for playing!\n");
    return 0;
}