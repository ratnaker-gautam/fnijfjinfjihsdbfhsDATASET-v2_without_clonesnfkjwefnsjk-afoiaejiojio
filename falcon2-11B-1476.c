//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 80
#define BALL_RADIUS 5
#define SCORE_LIMIT 5

// Function to move the left paddle
void moveLeftPaddle(int *paddlePosition, int *ballPosition) {
    if (*paddlePosition < 0) {
        *paddlePosition += 1;
    }
}

// Function to move the right paddle
void moveRightPaddle(int *paddlePosition, int *ballPosition) {
    if (*paddlePosition > 199) {
        *paddlePosition -= 1;
    }
}

// Function to update the ball's position
void updateBallPosition(int *ballPosition) {
    if (*ballPosition > 199) {
        *ballPosition = 0;
        *ballPosition -= 1;
    } else if (*ballPosition < 0) {
        *ballPosition = 199;
        *ballPosition += 1;
    } else {
        *ballPosition += 1;
    }
}

// Function to check if the ball hits the left paddle
int checkLeftPaddleHit(int *paddlePosition, int *ballPosition) {
    if (*ballPosition >= 0 && *ballPosition <= PADDLE_WIDTH) {
        if (*paddlePosition > *ballPosition && *paddlePosition < *ballPosition + BALL_RADIUS) {
            return 1;
        }
    }
    return 0;
}

// Function to check if the ball hits the right paddle
int checkRightPaddleHit(int *paddlePosition, int *ballPosition) {
    if (*ballPosition >= PADDLE_WIDTH && *ballPosition <= 199) {
        if (*paddlePosition > *ballPosition && *paddlePosition < *ballPosition + BALL_RADIUS) {
            return 1;
        }
    }
    return 0;
}

// Function to update the score
void updateScore(int *score, int *ballPosition) {
    if (checkLeftPaddleHit(score, ballPosition) && *score < SCORE_LIMIT) {
        *score += 1;
    }
    if (checkRightPaddleHit(score, ballPosition) && *score < SCORE_LIMIT) {
        *score += 1;
    }
}

// Function to move the AI paddle based on the ball's position
void moveAI(int *paddlePosition, int *ballPosition) {
    if (*ballPosition < (PADDLE_WIDTH / 2)) {
        *paddlePosition = *ballPosition - 1;
    } else {
        *paddlePosition = 199 - *ballPosition;
    }
}

// Function to update the ball's position
void updateBallPositionAI(int *ballPosition) {
    if (*ballPosition > 199) {
        *ballPosition = 0;
        *ballPosition -= 1;
    } else if (*ballPosition < 0) {
        *ballPosition = 199;
        *ballPosition += 1;
    } else {
        *ballPosition += 1;
    }
}

// Function to check if the AI paddle hits the ball
int checkAIHit(int *paddlePosition, int *ballPosition) {
    if (*ballPosition >= 0 && *ballPosition <= PADDLE_WIDTH) {
        if (*paddlePosition > *ballPosition && *paddlePosition < *ballPosition + BALL_RADIUS) {
            return 1;
        }
    }
    return 0;
}

// Main function
int main() {
    int score = 0;
    int ballPosition = 0;
    int paddlePosition = 80;

    // Loop until the game ends
    while (score < SCORE_LIMIT) {
        printf("Score: %d\n", score);

        // Move the left paddle
        moveLeftPaddle(&paddlePosition, &ballPosition);

        // Move the right paddle
        moveRightPaddle(&paddlePosition, &ballPosition);

        // Update the ball's position
        updateBallPosition(&ballPosition);

        // Check if the ball hits the left paddle
        if (checkLeftPaddleHit(&paddlePosition, &ballPosition)) {
            updateScore(&score, &ballPosition);
        }

        // Check if the ball hits the right paddle
        if (checkRightPaddleHit(&paddlePosition, &ballPosition)) {
            updateScore(&score, &ballPosition);
        }

        // Move the AI paddle
        moveAI(&paddlePosition, &ballPosition);

        // Update the ball's position
        updateBallPositionAI(&ballPosition);

        // Check if the AI paddle hits the ball
        if (checkAIHit(&paddlePosition, &ballPosition)) {
            printf("AI scored a point!\n");
        }

        // Update the score
        updateScore(&score, &ballPosition);

        // Update the position of the ball
        updateBallPosition(&ballPosition);
    }

    printf("Game over! Final score: %d\n", score);

    return 0;
}