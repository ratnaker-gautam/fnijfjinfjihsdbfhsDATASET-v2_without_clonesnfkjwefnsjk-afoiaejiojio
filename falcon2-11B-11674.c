//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global Variables
int ballX = 50;
int ballY = 50;
int paddleX = 50;
int paddleY = 20;
int paddleSpeed = 2;
int paddleLength = 10;
int ballSpeed = 3;
int score1 = 0;
int score2 = 0;

// Function Prototypes
void printPaddle(int x, int y, int length);
void printScore(int score1, int score2);
void movePaddle();
void moveBall();
void resetBall();

int main() {
    // Initializing the ball position
    srand(time(0));
    ballX = rand() % (800 - paddleLength) + paddleLength;
    ballY = rand() % (400 - paddleLength) + paddleLength;

    // Initializing the paddle position
    paddleX = 400;
    paddleY = 20;

    // Game loop
    while(1) {
        // Clear the screen
        system("cls");

        // Print the paddles and scores
        printPaddle(paddleX, paddleY, paddleLength);
        printScore(score1, score2);

        // Move the paddles
        movePaddle();

        // Move the ball
        moveBall();

        // Check for collision and update scores
        if (ballY <= 0 || ballY >= 400 || ballX <= 0 || ballX >= 800) {
            resetBall();
            score1++;
            score2++;
        }

        // Pause the game
        printf("Press Enter to continue...");
        getchar();
    }

    return 0;
}

void printPaddle(int x, int y, int length) {
    printf("+");
    for(int i = 0; i < length; i++) {
        printf("-");
        printf("+");
    }
    printf("+");
    printf("\n");
}

void printScore(int score1, int score2) {
    printf("%d  %d\n", score1, score2);
}

void movePaddle() {
    // Move the paddle
    if (paddleY >= 0 && paddleY <= 400) {
        paddleY += paddleSpeed;
    }
}

void moveBall() {
    // Move the ball
    if (ballX <= 800) {
        ballX += ballSpeed;
    } else {
        ballX = 0;
    }
    if (ballY <= 0) {
        ballY = 400;
    } else if (ballY >= 400) {
        ballY = 0;
    }
}

void resetBall() {
    // Reset the ball position
    ballX = rand() % (800 - paddleLength) + paddleLength;
    ballY = rand() % (400 - paddleLength) + paddleLength;
}