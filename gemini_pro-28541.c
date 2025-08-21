//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 60
#define HEIGHT 20
#define PADDLE_WIDTH 5
#define BALL_WIDTH 2
#define BALL_SPEED 5
#define AI_SPEED 3

int main() {
    // Initialize the game state
    int ballX = WIDTH / 2;
    int ballY = HEIGHT / 2;
    int ballDX = BALL_SPEED;
    int ballDY = BALL_SPEED;
    int paddle1Y = HEIGHT / 2;
    int paddle2Y = HEIGHT / 2;
    int score1 = 0;
    int score2 = 0;

    // Main game loop
    while (1) {
        // Clear the screen
        system("clear");

        // Print the score
        printf("Score: %d - %d\n", score1, score2);

        // Print the field
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == 0 || x == WIDTH - 1) {
                    printf("|");
                } else if (y == paddle1Y && x < PADDLE_WIDTH) {
                    printf("|");
                } else if (y == paddle2Y && x >= WIDTH - PADDLE_WIDTH) {
                    printf("|");
                } else if (y == ballY && x == ballX) {
                    printf("o");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Move the ball
        ballX += ballDX;
        ballY += ballDY;

        // Check if the ball hit the left or right wall
        if (ballX <= 0 || ballX >= WIDTH) {
            ballDX = -ballDX;
        }

        // Check if the ball hit the top or bottom wall
        if (ballY <= 0 || ballY >= HEIGHT) {
            ballDY = -ballDY;
        }

        // Check if the ball hit the left paddle
        if (ballX <= PADDLE_WIDTH && ballY >= paddle1Y && ballY <= paddle1Y + PADDLE_WIDTH) {
            ballDX = -ballDX;
        }

        // Check if the ball hit the right paddle
        if (ballX >= WIDTH - PADDLE_WIDTH && ballY >= paddle2Y && ballY <= paddle2Y + PADDLE_WIDTH) {
            ballDX = -ballDX;
        }

        // Check if the ball passed the left paddle
        if (ballX < 0) {
            score2++;
            ballX = WIDTH / 2;
            ballY = HEIGHT / 2;
            ballDX = BALL_SPEED;
            ballDY = BALL_SPEED;
        }

        // Check if the ball passed the right paddle
        if (ballX > WIDTH) {
            score1++;
            ballX = WIDTH / 2;
            ballY = HEIGHT / 2;
            ballDX = -BALL_SPEED;
            ballDY = -BALL_SPEED;
        }

        // Move the AI paddle using Reinforcement Learning
        if (ballDY > 0) {
            paddle2Y = fmin(paddle2Y + AI_SPEED, HEIGHT - PADDLE_WIDTH);
        } else {
            paddle2Y = fmax(paddle2Y - AI_SPEED, 0);
        }

        // Move the player paddle using user input
        int ch = getchar();
        if (ch == 'w') {
            paddle1Y = fmax(paddle1Y - AI_SPEED, 0);
        } else if (ch == 's') {
            paddle1Y = fmin(paddle1Y + AI_SPEED, HEIGHT - PADDLE_WIDTH);
        }
    }

    return 0;
}