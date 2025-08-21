//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define BALL_RADIUS 10
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20

#define LEFT 1
#define RIGHT 2

int main() {
    srand(time(NULL));

    int paddle_pos = WIDTH / 2 - PADDLE_WIDTH / 2;
    int ball_pos = WIDTH / 2 - BALL_RADIUS;

    int paddle_speed = 5;
    int ball_speed = 5;

    int paddle_dir = LEFT;
    int ball_dir = RIGHT;

    int score = 0;

    while (1) {
        // Clear the screen
        system("clear");

        // Draw the background
        printf("* ");
        for (int i = 0; i < HEIGHT; i++) {
            printf("+");
        }
        printf("*\n");

        // Draw the paddle
        printf("| ");
        for (int i = 0; i < PADDLE_HEIGHT; i++) {
            printf(" ");
        }
        printf("|\n");

        // Draw the ball
        printf("O ");
        for (int i = 0; i < BALL_RADIUS; i++) {
            printf(" ");
        }
        printf("O\n");

        // Update paddle position
        if (paddle_dir == LEFT) {
            paddle_pos -= paddle_speed;
        } else {
            paddle_pos += paddle_speed;
        }
        if (paddle_pos < 0) {
            paddle_pos = 0;
        } else if (paddle_pos > WIDTH - PADDLE_WIDTH) {
            paddle_pos = WIDTH - PADDLE_WIDTH;
        }

        // Update ball position
        if (ball_dir == LEFT) {
            ball_pos -= ball_speed;
        } else {
            ball_pos += ball_speed;
        }
        if (ball_pos < 0) {
            ball_pos = 0;
        } else if (ball_pos > WIDTH - BALL_RADIUS) {
            ball_pos = WIDTH - BALL_RADIUS;
        }

        // Check for collision with paddle
        if (ball_pos <= WIDTH / 2 - BALL_RADIUS + PADDLE_WIDTH / 2 &&
            ball_pos >= WIDTH / 2 - BALL_RADIUS - PADDLE_WIDTH / 2) {
            ball_dir =!ball_dir;
        }

        // Check for collision with wall
        if (ball_pos <= 0) {
            ball_dir =!ball_dir;
            ball_pos = WIDTH / 2 - BALL_RADIUS;
        } else if (ball_pos >= WIDTH - BALL_RADIUS) {
            ball_dir =!ball_dir;
            ball_pos = WIDTH / 2 - BALL_RADIUS;
        }

        // Check for collision with ball
        if (ball_pos <= BALL_RADIUS && ball_pos >= 0) {
            ball_dir =!ball_dir;
        } else if (ball_pos >= WIDTH - BALL_RADIUS - BALL_RADIUS &&
                  ball_pos <= WIDTH - BALL_RADIUS) {
            ball_dir =!ball_dir;
        }

        // Update ball position
        ball_pos += ball_dir;

        // Check for score
        if (ball_pos <= BALL_RADIUS && ball_pos >= 0) {
            score++;
        }

        // Display score
        printf("Score: %d\n", score);
    }

    return 0;
}