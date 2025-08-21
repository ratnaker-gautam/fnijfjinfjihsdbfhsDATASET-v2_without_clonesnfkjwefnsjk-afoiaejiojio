//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 40
#define PADDING 10

int main(int argc, char** argv) {
    int ball_x, ball_y;
    int paddle1_y, paddle2_y;
    int paddle1_x, paddle2_x;

    srand(time(NULL));

    printf("Welcome to Cryptic Pong!\n");

    ball_x = rand() % (WIDTH - PADDING);
    ball_y = rand() % (HEIGHT - PADDING);

    paddle1_y = HEIGHT / 2 - PADDING;
    paddle2_y = HEIGHT / 2 + PADDING;

    paddle1_x = PADDING;
    paddle2_x = WIDTH - PADDING;

    printf("Ball position: (%d, %d)\n", ball_x, ball_y);
    printf("Paddle 1 position: (%d, %d)\n", paddle1_x, paddle1_y);
    printf("Paddle 2 position: (%d, %d)\n", paddle2_x, paddle2_y);

    int score1 = 0, score2 = 0;

    while (1) {
        int ball_x_new, ball_y_new;

        if (ball_x >= WIDTH || ball_x < 0 || ball_y >= HEIGHT || ball_y < 0) {
            ball_x_new = rand() % (WIDTH - PADDING);
            ball_y_new = rand() % (HEIGHT - PADDING);
        } else {
            if (ball_y <= PADDING && ball_y >= 0 && ball_x <= paddle1_x && ball_x >= paddle1_x - PADDING) {
                ball_x_new = paddle1_x - PADDING;
                ball_y_new = ball_y - 1;
            } else if (ball_y >= HEIGHT - PADDING && ball_y <= HEIGHT - 1 && ball_x <= paddle2_x && ball_x >= paddle2_x - PADDING) {
                ball_x_new = paddle2_x - PADDING;
                ball_y_new = ball_y + 1;
            } else {
                ball_x_new = ball_x;
                ball_y_new = ball_y;
            }
        }

        if (ball_x_new >= WIDTH || ball_x_new < 0 || ball_y_new >= HEIGHT || ball_y_new < 0) {
            ball_x = rand() % (WIDTH - PADDING);
            ball_y = rand() % (HEIGHT - PADDING);
        } else {
            if (ball_y_new <= PADDING && ball_y_new >= 0 && ball_x_new <= paddle1_x && ball_x_new >= paddle1_x - PADDING) {
                ball_x = paddle1_x - PADDING;
                ball_y = ball_y_new - 1;
            } else if (ball_y_new >= HEIGHT - PADDING && ball_y_new <= HEIGHT - 1 && ball_x_new <= paddle2_x && ball_x_new >= paddle2_x - PADDING) {
                ball_x = paddle2_x - PADDING;
                ball_y = ball_y_new + 1;
            } else {
                ball_x = ball_x_new;
                ball_y = ball_y_new;
            }
        }

        printf("Ball position: (%d, %d)\n", ball_x, ball_y);

        if (ball_x <= 0) {
            score1++;
            printf("Score 1: %d\n", score1);
            printf("Score 2: %d\n", score2);
        } else if (ball_x >= WIDTH) {
            score2++;
            printf("Score 1: %d\n", score1);
            printf("Score 2: %d\n", score2);
        }

        if (score1 == 10 || score2 == 10) {
            printf("Game over! Score 1: %d, Score 2: %d\n", score1, score2);
            break;
        }

        printf("\n");
    }

    return 0;
}