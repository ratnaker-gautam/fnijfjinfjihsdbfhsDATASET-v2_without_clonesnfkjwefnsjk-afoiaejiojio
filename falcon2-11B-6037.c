//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

#define BALL_RADIUS 10
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100

#define PADDLE_VELOCITY 10

int main()
{
    // Initialize the ball and paddle positions
    int ballX = (WIDTH / 2) - BALL_RADIUS;
    int ballY = (HEIGHT / 2) - BALL_RADIUS;

    int paddle1X = WIDTH / 2 - PADDLE_WIDTH;
    int paddle1Y = HEIGHT / 2;

    int paddle2X = WIDTH / 2 + PADDLE_WIDTH;
    int paddle2Y = HEIGHT / 2;

    // Set the ball's initial velocity
    int ballVelX = (rand() % 2) - 1;
    int ballVelY = (rand() % 2) - 1;

    // Initialize the paddle velocities
    int paddle1VelX = 0;
    int paddle1VelY = 0;

    int paddle2VelX = 0;
    int paddle2VelY = 0;

    // Game loop
    while (1)
    {
        // Clear the screen
        printf("\033[2J");

        // Calculate the ball's new position
        ballX += ballVelX;
        ballY += ballVelY;

        // Check for collision with the top and bottom walls
        if (ballY <= BALL_RADIUS)
        {
            ballVelY = -ballVelY;
        }
        else if (ballY >= HEIGHT - BALL_RADIUS)
        {
            ballVelY = -ballVelY;
        }

        // Check for collision with the left and right walls
        if (ballX <= BALL_RADIUS || ballX >= WIDTH - BALL_RADIUS)
        {
            ballVelX = -ballVelX;
        }

        // Check for collision with the paddles
        if (ballX >= paddle1X && ballX <= paddle1X + PADDLE_WIDTH && ballY >= paddle1Y && ballY <= paddle1Y + PADDLE_HEIGHT)
        {
            ballVelX = -ballVelX;
        }
        else if (ballX >= paddle2X && ballX <= paddle2X + PADDLE_WIDTH && ballY >= paddle2Y && ballY <= paddle2Y + PADDLE_HEIGHT)
        {
            ballVelX = -ballVelX;
        }

        // Check for collision with the paddles
        if (paddle1Y <= ballY + BALL_RADIUS && paddle1Y + PADDLE_HEIGHT >= ballY - BALL_RADIUS && ballVelY > 0)
        {
            ballVelY = -ballVelY;
            paddle1VelX = -PADDLE_VELOCITY;
        }
        else if (paddle2Y <= ballY + BALL_RADIUS && paddle2Y + PADDLE_HEIGHT >= ballY - BALL_RADIUS && ballVelY > 0)
        {
            ballVelY = -ballVelY;
            paddle2VelX = -PADDLE_VELOCITY;
        }

        // Update the ball and paddle positions
        ballX += ballVelX;
        ballY += ballVelY;

        paddle1X += paddle1VelX;
        paddle1Y += paddle1VelY;

        paddle2X += paddle2VelX;
        paddle2Y += paddle2VelY;

        // Update the screen
        printf("Ball: (%d, %d)\n", ballX, ballY);
        printf("Paddle 1: (%d, %d)\n", paddle1X, paddle1Y);
        printf("Paddle 2: (%d, %d)\n", paddle2X, paddle2Y);

        // Sleep for a short period of time to control the frame rate
        sleep(1);
    }

    return 0;
}