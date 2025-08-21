//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int BALL_RADIUS = 20;
const int BRICK_WIDTH = 40;
const int BRICK_HEIGHT = 20;
const int BRICK_GAP = 2;
const int NUM_BRICKS_X = (SCREEN_WIDTH - (BRICK_WIDTH + BRICK_GAP)) / (BRICK_WIDTH + BRICK_GAP);
const int NUM_BRICKS_Y = (SCREEN_HEIGHT - (BRICK_HEIGHT + BRICK_GAP)) / (BRICK_HEIGHT + BRICK_GAP);

int main() {
    // Initialize the screen
    system("clear");
    printf("Breakout Game Clone\n");

    // Initialize the paddle
    int paddle_x = SCREEN_WIDTH / 2;
    int paddle_y = SCREEN_HEIGHT - 40;

    // Initialize the ball
    int ball_x = SCREEN_WIDTH / 2;
    int ball_y = SCREEN_HEIGHT / 2;
    int ball_dx = 2;
    int ball_dy = 2;

    // Initialize the bricks
    int bricks[NUM_BRICKS_Y][NUM_BRICKS_X];
    for (int i = 0; i < NUM_BRICKS_Y; i++) {
        for (int j = 0; j < NUM_BRICKS_X; j++) {
            bricks[i][j] = 1;
        }
    }

    // Main game loop
    while (1) {
        // Clear the screen
        printf(" ");
        for (int i = 0; i < SCREEN_WIDTH; i++) {
            printf(" ");
        }
        printf("\n");

        // Move the ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check for ball collision with paddle
        if (ball_x <= BALL_RADIUS + 1 && ball_x >= BALL_RADIUS - 1 && ball_y == paddle_y + 20 && ball_dy > 0) {
            ball_dy *= -1;
        }

        // Check for ball collision with bricks
        for (int i = 0; i < NUM_BRICKS_Y; i++) {
            for (int j = 0; j < NUM_BRICKS_X; j++) {
                if (ball_x >= j * (BRICK_WIDTH + BRICK_GAP) && ball_x <= (j + 1) * (BRICK_WIDTH + BRICK_GAP) && ball_y >= i * (BRICK_HEIGHT + BRICK_GAP) && ball_y <= (i + 1) * (BRICK_HEIGHT + BRICK_GAP)) {
                    ball_dy *= -1;
                    bricks[i][j] = 0;
                    printf("You lost!\n");
                    break;
                }
            }
        }

        // Check for ball collision with bottom of screen
        if (ball_y + BALL_RADIUS >= SCREEN_HEIGHT) {
            ball_dy *= -1;
        }

        // Move the paddle
        if (paddle_x < BALL_RADIUS + 1) {
            paddle_x += 5;
        } else if (paddle_x > SCREEN_WIDTH - BALL_RADIUS - 1) {
            paddle_x -= 5;
        }

        // Draw the screen
        printf(" ");
        for (int i = 0; i < SCREEN_WIDTH; i++) {
            printf("%d ", (i == paddle_x)? "*" : " ");
        }
        printf("\n");
        for (int i = 0; i < SCREEN_HEIGHT; i++) {
            printf(" ");
            for (int j = 0; j < SCREEN_WIDTH; j++) {
                if (bricks[i][j] == 0) {
                    printf(" ");
                } else {
                    printf("#");
                }
            }
            printf("\n");
        }

        // Move the ball
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Sleep for 10 milliseconds
        usleep(100000);
    }
    return 0;
}