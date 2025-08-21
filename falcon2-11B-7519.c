//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main(int argc, char **argv) {
    // Define constants
    const int WIDTH = 800;
    const int HEIGHT = 600;
    const int PADDING = 50;
    const int BALL_RADIUS = 20;
    const int PADDLE_WIDTH = 80;
    const int PADDLE_HEIGHT = 20;
    const int PADDLE_OFFSET = 10;
    const int SPEED = 5;
    const int SCORE = 0;

    // Initialize game
    srand(time(0));
    int paddle1x = WIDTH / 2 - PADDLE_WIDTH / 2;
    int paddle2x = WIDTH / 2 + PADDLE_WIDTH / 2;
    int ballx = (WIDTH - BALL_RADIUS * 2) / 2;
    int bally = HEIGHT / 2 - BALL_RADIUS;
    int paddle1y = HEIGHT - PADDLE_HEIGHT - PADDLE_OFFSET;
    int paddle2y = HEIGHT - PADDLE_HEIGHT - PADDLE_OFFSET;
    int score1 = 0;
    int score2 = 0;

    // Game loop
    while (1) {
        // Clear screen
        printf("\033[H\033[J");

        // Move ball
        ballx += (rand() % 2) * SPEED;
        if (ballx < BALL_RADIUS) ballx = BALL_RADIUS;
        if (ballx > WIDTH - BALL_RADIUS) ballx = WIDTH - BALL_RADIUS;
        if (bally < BALL_RADIUS) bally = BALL_RADIUS;
        if (bally > HEIGHT - BALL_RADIUS) bally = HEIGHT - BALL_RADIUS;

        // Move paddle 1
        if (paddle1y < PADDLE_HEIGHT - PADDLE_OFFSET) {
            paddle1y += (rand() % 2) * SPEED;
            if (paddle1y < PADDLE_HEIGHT - PADDLE_OFFSET) paddle1y = PADDLE_HEIGHT - PADDLE_OFFSET;
        } else {
            paddle1y = PADDLE_HEIGHT - PADDLE_OFFSET;
        }
        paddle1x = WIDTH / 2 - PADDLE_WIDTH / 2;

        // Move paddle 2
        if (paddle2y < PADDLE_HEIGHT - PADDLE_OFFSET) {
            paddle2y += (rand() % 2) * SPEED;
            if (paddle2y < PADDLE_HEIGHT - PADDLE_OFFSET) paddle2y = PADDLE_HEIGHT - PADDLE_OFFSET;
        } else {
            paddle2y = PADDLE_HEIGHT - PADDLE_OFFSET;
        }
        paddle2x = WIDTH / 2 + PADDLE_WIDTH / 2;

        // Check for collision
        if (ballx < (paddle1x - BALL_RADIUS) && ballx > (paddle1x + BALL_RADIUS) && bally < (paddle1y + PADDLE_HEIGHT) && bally > (paddle1y - PADDLE_HEIGHT)) {
            ballx = (WIDTH - BALL_RADIUS * 2) / 2;
            bally = HEIGHT / 2 - BALL_RADIUS;
            score2 += 1;
        }
        if (ballx < (paddle2x - BALL_RADIUS) && ballx > (paddle2x + BALL_RADIUS) && bally < (paddle2y + PADDLE_HEIGHT) && bally > (paddle2y - PADDLE_HEIGHT)) {
            ballx = (WIDTH - BALL_RADIUS * 2) / 2;
            bally = HEIGHT / 2 - BALL_RADIUS;
            score1 += 1;
        }

        // Draw
        printf("P1: %d | P2: %d\n", score1, score2);
        printf("Score: %d | %d\n", score1, score2);
        printf("Ball: (%d, %d)\n", ballx, bally);
        printf("P1: (%d, %d)\n", paddle1x, paddle1y);
        printf("P2: (%d, %d)\n", paddle2x, paddle2y);

        // Delay
        sleep(1);
    }
    return 0;
}