//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Define constants
#define WIDTH 80
#define HEIGHT 50
#define PADDING 2
#define SPEED 5
#define SCORE_LIMIT 3

// Define the main function
int main() {
    // Initialize the game
    printf("Pong\n");
    printf("-----------------------------\n");
    printf("|   A  |   B  |\n");
    printf("| __|__|__|\n");
    printf("|   C  |   D  |\n");
    printf("| __|__|__|\n");
    printf("|   E  |   F  |\n");
    printf("| __|__|__|\n");
    printf("|   G  |   H  |\n");
    printf("| __|__|__|\n");
    printf("-----------------------------\n");

    // Set the initial paddle positions
    int paddleA = (HEIGHT / 2) - 1;
    int paddleB = (HEIGHT / 2) + 1;

    // Set the initial ball position
    int ballX = (WIDTH / 2) - 1;
    int ballY = (HEIGHT / 2) - 1;

    // Set the score limit
    int scoreA = 0;
    int scoreB = 0;

    // Set the direction of the ball
    bool directionX = 1;
    bool directionY = 1;

    // Main game loop
    while (true) {
        // Update the ball position
        if (directionY) {
            ballY += SPEED;
        } else {
            ballY -= SPEED;
        }
        if (ballY <= 0) {
            directionY = -1;
            ballY = 0;
        } else if (ballY >= HEIGHT - 1) {
            directionY = 1;
            ballY = HEIGHT - 1;
        }
        if (directionX) {
            ballX += SPEED;
        } else {
            ballX -= SPEED;
        }
        if (ballX <= 0) {
            directionX = -1;
            ballX = 0;
        } else if (ballX >= WIDTH - 1) {
            directionX = 1;
            ballX = WIDTH - 1;
        }

        // Update the paddle positions
        paddleA += (directionX == -1)? -1 : 1;
        paddleB += (directionX == 1)? 1 : -1;

        // Check for collisions
        if (ballX == (paddleA - 1) && ballY == (paddleA - 1) - 1) {
            directionY = -1;
            scoreA++;
            printf("SCORE A: %d\n", scoreA);
        }
        if (ballX == (paddleB + 1) && ballY == (paddleB + 1) + 1) {
            directionY = 1;
            scoreB++;
            printf("SCORE B: %d\n", scoreB);
        }

        // Check if the game is over
        if (scoreA >= SCORE_LIMIT || scoreB >= SCORE_LIMIT) {
            break;
        }

        // Update the display
        printf("Pong\n");
        printf("-----------------------------\n");
        printf("|   A  |   B  |\n");
        printf("| __|__|__|\n");
        printf("|   C  |   D  |\n");
        printf("| __|__|__|\n");
        printf("|   E  |   F  |\n");
        printf("| __|__|__|\n");
        printf("|   G  |   H  |\n");
        printf("| __|__|__|\n");
        printf("-----------------------------\n");
        printf("|   A  | %d  |   B  |\n", scoreA);
        printf("| __|__|__|\n");
        printf("|   C  | %d  |   D  |\n", scoreB);
        printf("| __|__|__|\n");
        printf("|   E  |   F  |\n");
        printf("| __|__|__|\n");
        printf("|   G  |   H  |\n");
        printf("| __|__|__|\n");
        printf("-----------------------------\n");

        // Sleep for a short amount of time
        sleep(0.1);
    }

    // Display the final score
    printf("Game over!\n");
    printf("-----------------------------\n");
    printf("|   A  | %d  |   B  |\n", scoreA);
    printf("| __|__|__|\n");
    printf("|   C  | %d  |   D  |\n", scoreB);
    printf("| __|__|__|\n");
    printf("|   E  |   F  |\n");
    printf("| __|__|__|\n");
    printf("|   G  |   H  |\n");
    printf("| __|__|__|\n");
    printf("-----------------------------\n");

    return 0;
}