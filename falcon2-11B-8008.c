//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 8
#define PADDLE_HEIGHT 24
#define PADDLE_SPEED 4
#define PADDLE_MOVE_SPEED 5
#define BALL_RADIUS 2
#define BALL_SPEED 2

int paddle_y;
int paddle_x;

int ball_x;
int ball_y;
int ball_dx;
int ball_dy;

int player_score = 0;
int computer_score = 0;

int rand_num() {
    return rand() % 2;
}

void draw_paddle(int y, int x) {
    int y_start = y - PADDLE_HEIGHT / 2;
    int y_end = y + PADDLE_HEIGHT / 2;
    int x_start = x - PADDLE_WIDTH / 2;
    int x_end = x + PADDLE_WIDTH / 2;

    printf("  |");
    for (int i = x_start; i < x_end; i++) {
        if (y_start <= y && y_end >= y) {
            printf(" O");
        } else {
            printf("-");
        }
    }
    printf("  |\n");
}

void draw_ball(int y, int x) {
    int y_start = y - BALL_RADIUS;
    int y_end = y + BALL_RADIUS;
    int x_start = x - BALL_RADIUS;
    int x_end = x + BALL_RADIUS;

    for (int i = y_start; i < y_end; i++) {
        for (int j = x_start; j < x_end; j++) {
            if (i == y && j == x) {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x < 0 || ball_x > WIDTH) {
        ball_dx = -ball_dx;
    }

    if (ball_y < 0 || ball_y > HEIGHT) {
        ball_dy = -ball_dy;
    }
}

void move_paddle() {
    paddle_x += PADDLE_MOVE_SPEED;

    if (paddle_x < 0) {
        paddle_x = 0;
    } else if (paddle_x > WIDTH - PADDLE_WIDTH) {
        paddle_x = WIDTH - PADDLE_WIDTH;
    }
}

void check_collision(int y, int x) {
    int paddle_y_start = y - PADDLE_HEIGHT / 2;
    int paddle_y_end = y + PADDLE_HEIGHT / 2;
    int paddle_x_start = x - PADDLE_WIDTH / 2;
    int paddle_x_end = x + PADDLE_WIDTH / 2;

    if (ball_y >= paddle_y_start && ball_y <= paddle_y_end && ball_x >= paddle_x_start && ball_x <= paddle_x_end) {
        ball_dx *= -1;
        ball_dy *= -1;
        player_score++;
        if (player_score > computer_score) {
            printf("Player wins!\n");
        } else {
            printf("Computer wins!\n");
        }
    }
}

int main() {
    srand(time(NULL));
    paddle_y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    paddle_x = WIDTH / 2 - PADDLE_WIDTH / 2;
    ball_x = WIDTH / 2 - BALL_RADIUS;
    ball_y = HEIGHT / 2 - BALL_RADIUS;
    ball_dx = rand_num()? 1 : -1;
    ball_dy = rand_num()? 1 : -1;
    while (1) {
        move_paddle();
        move_ball();
        draw_ball(ball_y, ball_x);
        draw_paddle(paddle_y, paddle_x);
        check_collision(paddle_y, paddle_x);
        printf("\n");
    }
}