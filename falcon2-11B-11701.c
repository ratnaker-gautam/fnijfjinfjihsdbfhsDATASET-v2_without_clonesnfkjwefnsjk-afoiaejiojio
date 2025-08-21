//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 400
#define HEIGHT 300
#define BALL_SIZE 20
#define PADDLE_SIZE 100
#define BALL_SPEED 4

// Global variables
int ball_x, ball_y;
int paddle_x, paddle_y;
int paddle_dir = 1;
int ball_speed = BALL_SPEED;
int score = 0;

void init_game() {
    srand(time(NULL));
    ball_x = (int) (WIDTH / 2);
    ball_y = (int) (HEIGHT / 2);
    paddle_x = (int) (WIDTH / 2);
    paddle_y = (int) (HEIGHT / 2);
}

void draw_screen() {
    // Draw the background
    printf(" ");
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");

    // Draw the paddle
    printf("Paddle: ");
    for (int i = 0; i < PADDLE_SIZE; i++) {
        printf("#");
    }
    printf("\n");

    // Draw the ball
    printf("Ball: ");
    for (int i = 0; i < BALL_SIZE; i++) {
        printf("#");
    }
    printf("\n");

    // Draw the score
    printf("Score: %d\n", score);
}

void move_paddle() {
    if (paddle_dir == 1) {
        paddle_y += 1;
    } else {
        paddle_y -= 1;
    }
    paddle_y = paddle_y > (HEIGHT / 2) - PADDLE_SIZE? (HEIGHT / 2) - PADDLE_SIZE : paddle_y;
    paddle_y = paddle_y < 0? 0 : paddle_y;
}

void move_ball() {
    ball_x += ball_speed;
    ball_y += ball_speed;
    if (ball_x < BALL_SIZE) {
        ball_x = BALL_SIZE;
    } else if (ball_x > (WIDTH - BALL_SIZE)) {
        ball_x = (WIDTH - BALL_SIZE);
    }
    if (ball_y < BALL_SIZE) {
        ball_y = BALL_SIZE;
    } else if (ball_y > (HEIGHT - BALL_SIZE)) {
        ball_y = (HEIGHT - BALL_SIZE);
    }
}

int main() {
    srand(time(NULL));
    init_game();
    while (1) {
        draw_screen();
        move_paddle();
        move_ball();
        printf("Press any key to continue...");
        getchar();
    }
    return 0;
}