//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SCREEN_WIDTH 600
#define SCREEN_HEIGHT 400
#define BALL_RADIUS 10
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20

#define PADDLE_SPEED 5

#define BALL_SPEED 4

int main()
{
    // Initialize the screen
    printf("Press any key to start\n");
    getchar();

    // Create the ball
    int ballX = (SCREEN_WIDTH / 2) - BALL_RADIUS;
    int ballY = (SCREEN_HEIGHT / 2) - BALL_RADIUS;

    // Create the paddle
    int paddleX = (SCREEN_WIDTH / 2) - PADDLE_WIDTH / 2;
    int paddleY = SCREEN_HEIGHT - PADDLE_HEIGHT - 10;

    // Set the initial velocity of the ball
    int ballSpeedX = -BALL_SPEED;
    int ballSpeedY = BALL_SPEED;

    while (1)
    {
        // Clear the screen
        printf("\033[2J");
        printf("\033[1;1H");

        // Draw the ball
        printf("X: %d\n", ballX);
        printf("Y: %d\n", ballY);
        printf("SpeedX: %d\n", ballSpeedX);
        printf("SpeedY: %d\n", ballSpeedY);

        // Check if the ball hits the top or bottom of the screen
        if (ballY + BALL_RADIUS < 0 || ballY + BALL_RADIUS > SCREEN_HEIGHT)
        {
            ballSpeedY = -ballSpeedY;
        }

        // Check if the ball hits the left or right side of the screen
        if (ballX - BALL_RADIUS < 0 || ballX + BALL_RADIUS > SCREEN_WIDTH)
        {
            ballSpeedX = -ballSpeedX;
        }

        // Update the ball's position
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        // Check if the ball hits the paddle
        if (ballX < (paddleX + PADDLE_WIDTH / 2) && ballX > (paddleX - PADDLE_WIDTH / 2))
        {
            if (ballY > paddleY - BALL_RADIUS && ballY < paddleY + PADDLE_HEIGHT + BALL_RADIUS)
            {
                ballSpeedY = -ballSpeedY;
            }
        }

        // Check if the ball hits a brick
        int brickX = (SCREEN_WIDTH / 2) - 50;
        int brickY = (SCREEN_HEIGHT / 2) - 50;
        int brickWidth = 50;
        int brickHeight = 50;

        if (ballX < (brickX + brickWidth / 2) && ballX > (brickX - brickWidth / 2))
        {
            if (ballY > brickY - BALL_RADIUS && ballY < brickY + brickHeight + BALL_RADIUS)
            {
                ballSpeedY = -ballSpeedY;
            }
        }

        // Update the paddle's position
        if (ballX - PADDLE_WIDTH / 2 < paddleX && ballX + PADDLE_WIDTH / 2 > paddleX)
        {
            paddleY += PADDLE_SPEED;
        }

        // Draw the paddle
        printf("Paddle X: %d\n", paddleX);
        printf("Paddle Y: %d\n", paddleY);

        // Update the ball's position
        printf("Ball X: %d\n", ballX);
        printf("Ball Y: %d\n", ballY);
        printf("Speed X: %d\n", ballSpeedX);
        printf("Speed Y: %d\n", ballSpeedY);

        // Check if the ball hits the bottom of the screen
        if (ballY + BALL_RADIUS > SCREEN_HEIGHT)
        {
            printf("Game Over\n");
            break;
        }

        // Check if the ball hits the top of the screen
        if (ballY - BALL_RADIUS < 0)
        {
            printf("Game Over\n");
            break;
        }
    }

    return 0;
}