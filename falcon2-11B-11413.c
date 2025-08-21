//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 300
#define BALL_RADIUS 20
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BRICKS_COUNT 20
#define BRICK_WIDTH 50
#define BRICK_HEIGHT 10

#define LEFT_KEY 37
#define RIGHT_KEY 39
#define UP_KEY 38
#define DOWN_KEY 40

// Global variables
int score = 0;
int ball_x = (WIDTH - BALL_RADIUS) / 2;
int ball_y = (HEIGHT - BALL_RADIUS) / 2;
int paddle_x = WIDTH / 2;
int paddle_y = HEIGHT / 2;
int bricks_x[BRICKS_COUNT] = {250, 200, 150, 100, 50, 0};
int bricks_y[BRICKS_COUNT] = {0, 10, 20, 30, 40, 50};
int bricks_score[BRICKS_COUNT] = {10, 20, 30, 40, 50, 60};

int main(int argc, char **argv) {
    // Initialize the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1)
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }

    // Initialize the ball, paddle, and bricks
    srand(time(NULL));
    ball_x = rand() % (WIDTH - BALL_RADIUS);
    ball_y = rand() % (HEIGHT - BALL_RADIUS);
    paddle_x = WIDTH / 2;
    paddle_y = HEIGHT / 2;
    for (int i = 0; i < BRICKS_COUNT; i++) {
        bricks_x[i] = rand() % (WIDTH - BRICK_WIDTH);
        bricks_y[i] = rand() % (HEIGHT - BRICK_HEIGHT);
    }

    // Game loop
    while (1) {
        // Draw the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1)
                    printf("*");
                else
                    printf(" ");
            }
            printf("\n");
        }

        // Update the ball's position
        if (ball_y >= HEIGHT - BALL_RADIUS || ball_y <= BALL_RADIUS)
            ball_y = (HEIGHT - BALL_RADIUS) / 2;
        if (ball_x >= WIDTH - BALL_RADIUS || ball_x <= BALL_RADIUS)
            ball_x = (WIDTH - BALL_RADIUS) / 2;
        if (ball_x < 0 + BALL_RADIUS)
            ball_x = 0 + BALL_RADIUS;
        if (ball_x > WIDTH - BALL_RADIUS)
            ball_x = WIDTH - BALL_RADIUS;
        if (ball_y < 0 + BALL_RADIUS)
            ball_y = 0 + BALL_RADIUS;
        if (ball_y > HEIGHT - BALL_RADIUS)
            ball_y = HEIGHT - BALL_RADIUS;

        // Update the paddle's position
        if (paddle_x < 0 + PADDLE_WIDTH)
            paddle_x = 0 + PADDLE_WIDTH;
        if (paddle_x > WIDTH - PADDLE_WIDTH)
            paddle_x = WIDTH - PADDLE_WIDTH;
        if (paddle_y < 0 + PADDLE_HEIGHT)
            paddle_y = 0 + PADDLE_HEIGHT;
        if (paddle_y > HEIGHT - PADDLE_HEIGHT)
            paddle_y = HEIGHT - PADDLE_HEIGHT;

        // Move the ball
        if (paddle_y < ball_y)
            ball_y += 1;
        else if (paddle_y > ball_y)
            ball_y -= 1;

        // Bounce the ball off the walls and paddle
        if (ball_x < paddle_x + PADDLE_WIDTH && abs(ball_y - paddle_y) < PADDLE_HEIGHT / 2)
            ball_x = paddle_x + PADDLE_WIDTH;
        if (ball_x > paddle_x && abs(ball_y - paddle_y) < PADDLE_HEIGHT / 2)
            ball_x = paddle_x;

        // Bounce the ball off the top and bottom walls
        if (ball_y < BALL_RADIUS)
            ball_y = BALL_RADIUS;
        if (ball_y > HEIGHT - BALL_RADIUS)
            ball_y = HEIGHT - BALL_RADIUS;

        // Bounce the ball off the left and right walls
        if (ball_x < BALL_RADIUS)
            ball_x = BALL_RADIUS;
        if (ball_x > WIDTH - BALL_RADIUS)
            ball_x = WIDTH - BALL_RADIUS;

        // Bounce the ball off the bricks
        for (int i = 0; i < BRICKS_COUNT; i++) {
            if (abs(ball_x - bricks_x[i]) < BALL_RADIUS && abs(ball_y - bricks_y[i]) < BALL_RADIUS) {
                score += bricks_score[i];
                ball_x = rand() % (WIDTH - BALL_RADIUS);
                ball_y = rand() % (HEIGHT - BALL_RADIUS);
                break;
            }
        }

        // Move the bricks up
        for (int i = 0; i < BRICKS_COUNT; i++) {
            bricks_x[i] += 1;
            if (bricks_x[i] >= WIDTH)
                bricks_x[i] = 0;
            bricks_y[i] += 1;
            if (bricks_y[i] >= HEIGHT)
                bricks_y[i] = 0;
        }

        // Move the paddle up
        if (paddle_y < ball_y)
            paddle_y += 1;

        // Move the ball to the bottom of the screen
        if (ball_y > HEIGHT - BALL_RADIUS) {
            ball_y = HEIGHT - BALL_RADIUS;
            ball_x = rand() % (WIDTH - BALL_RADIUS);
            ball_y = rand() % (HEIGHT - BALL_RADIUS);
            score += bricks_score[0];
        }

        // Pause the game
        printf("Score: %d\n", score);
        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}