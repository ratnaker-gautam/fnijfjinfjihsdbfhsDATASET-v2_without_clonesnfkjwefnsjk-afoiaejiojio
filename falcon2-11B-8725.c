//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PADDLE_HEIGHT 10
#define PADDLE_WIDTH 4
#define BALL_RADIUS 3
#define WIDTH 80
#define HEIGHT 40
#define BALL_SPEED 3

// Define the colors for the ball and paddles
#define BALL_COLOR "yellow"
#define PADDLE_COLOR "black"

int main() {
    // Initialize the game board
    char gameBoard[HEIGHT][WIDTH] = {0};

    // Create the paddles
    char paddle1[PADDLE_HEIGHT][PADDLE_WIDTH] = {0};
    char paddle2[PADDLE_HEIGHT][PADDLE_WIDTH] = {0};

    // Create the ball
    char ball[BALL_RADIUS][BALL_RADIUS] = {0};

    // Initialize the ball's position and velocity
    int ballX = WIDTH / 2 - BALL_RADIUS;
    int ballY = HEIGHT / 2 - BALL_RADIUS;
    int ballSpeedX = BALL_SPEED;
    int ballSpeedY = BALL_SPEED;

    // Start the game loop
    while (1) {
        // Clear the screen
        printf("\033[2J");
        printf("\033[H");

        // Draw the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (gameBoard[i][j] == 'X') {
                    printf("X");
                } else if (gameBoard[i][j] == 'O') {
                    printf("O");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Update the ball's position and velocity
        ballX += ballSpeedX;
        ballY += ballSpeedY;

        // Check for collisions with the paddles
        if (ballX < 0 || ballX > WIDTH - 1 || ballY < 0 || ballY > HEIGHT - 1) {
            ballSpeedX *= -1;
            ballSpeedY *= -1;
        } else if (ballY < BALL_RADIUS || ballY > HEIGHT - BALL_RADIUS) {
            ballSpeedY *= -1;
        }

        // Check for collisions with the paddles
        if (ballY <= PADDLE_HEIGHT && ballX >= 0 && ballX <= WIDTH - PADDLE_WIDTH) {
            if (gameBoard[ballY + BALL_RADIUS][ballX + BALL_RADIUS]!= 'X' &&
                gameBoard[ballY + BALL_RADIUS][ballX + BALL_RADIUS]!= 'O') {
                gameBoard[ballY + BALL_RADIUS][ballX + BALL_RADIUS] = 'O';
                ballSpeedX *= -1;
            }
        } else if (ballY <= PADDLE_HEIGHT && ballX >= WIDTH - PADDLE_WIDTH && ballX <= WIDTH - 1) {
            if (gameBoard[ballY + BALL_RADIUS][ballX - BALL_RADIUS]!= 'X' &&
                gameBoard[ballY + BALL_RADIUS][ballX - BALL_RADIUS]!= 'O') {
                gameBoard[ballY + BALL_RADIUS][ballX - BALL_RADIUS] = 'O';
                ballSpeedX *= -1;
            }
        }

        // Draw the ball
        for (int i = 0; i < BALL_RADIUS; i++) {
            for (int j = 0; j < BALL_RADIUS; j++) {
                printf("%c", ball[i][j]);
            }
        }
        printf("\n");

        // Draw the paddles
        for (int i = 0; i < PADDLE_HEIGHT; i++) {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf("%c", paddle1[i][j]);
            }
        }
        printf("\n");
        for (int i = 0; i < PADDLE_HEIGHT; i++) {
            for (int j = 0; j < PADDLE_WIDTH; j++) {
                printf("%c", paddle2[i][j]);
            }
        }
        printf("\n");

        // Delay for the next frame
        sleep(0.1);
    }

    return 0;
}