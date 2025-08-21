//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 80
#define BALL_RADIUS 5
#define BALL_SPEED 2

void draw_paddle(int x, int y, int width, int height) {
    printf("  +%d", y);
    for (int i = 0; i < width; i++) {
        printf("---");
    }
    printf("\n");
    printf("  |");
    for (int i = 0; i < width; i++) {
        printf("---");
    }
    printf("\n");
    printf("  %d", x);
    for (int i = 0; i < width; i++) {
        printf("---");
    }
    printf("\n");
}

void draw_ball(int x, int y, int radius) {
    for (int i = 0; i < radius; i++) {
        printf("*");
    }
    printf("\n");
}

void draw_game(int x, int y, int width, int height) {
    for (int i = 0; i < width; i++) {
        printf("-");
    }
    printf("\n");
    for (int i = 0; i < height; i++) {
        printf("|");
    }
    printf("\n");
    for (int i = 0; i < width; i++) {
        printf("-");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int paddle_x = 400;
    int paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    int ball_x = 400;
    int ball_y = HEIGHT / 2;
    int score = 0;

    draw_game(WIDTH, HEIGHT, WIDTH, HEIGHT);
    draw_paddle(paddle_x, paddle_y, PADDLE_WIDTH, PADDLE_HEIGHT);
    draw_ball(ball_x, ball_y, BALL_RADIUS);

    while (1) {
        if (ball_x >= WIDTH - BALL_RADIUS || ball_x <= BALL_RADIUS || ball_y >= HEIGHT - BALL_RADIUS || ball_y <= BALL_RADIUS) {
            ball_x = 400;
            ball_y = HEIGHT / 2;
            score++;
            draw_game(WIDTH, HEIGHT, WIDTH, HEIGHT);
            draw_paddle(paddle_x, paddle_y, PADDLE_WIDTH, PADDLE_HEIGHT);
            draw_ball(ball_x, ball_y, BALL_RADIUS);
        }

        if (ball_x <= paddle_x && ball_y >= paddle_y && ball_y <= paddle_y + PADDLE_HEIGHT) {
            ball_x = 400;
            ball_y = HEIGHT / 2;
            score++;
            draw_game(WIDTH, HEIGHT, WIDTH, HEIGHT);
            draw_paddle(paddle_x, paddle_y, PADDLE_WIDTH, PADDLE_HEIGHT);
            draw_ball(ball_x, ball_y, BALL_RADIUS);
        }

        if (score >= 10) {
            printf("You Win!");
            break;
        }

        ball_x += BALL_SPEED;
    }

    return 0;
}