//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 60
#define PADDING 3

int paddle_pos = 35;
int paddle_speed = 5;

int ball_pos = WIDTH/2 - 10;
int ball_speed_x = 3;
int ball_speed_y = -3;

void move_paddle(int dir) {
    if (paddle_pos + dir >= 0 && paddle_pos + dir <= WIDTH - PADDING) {
        paddle_pos += dir;
    }
}

void update_ball() {
    ball_pos += ball_speed_x;
    if (ball_pos + PADDING < 0) {
        ball_speed_x = -ball_speed_x;
    }
    if (ball_pos + PADDING + 20 >= WIDTH) {
        ball_speed_x = -ball_speed_x;
        ball_pos -= 20;
    }
    ball_pos += ball_speed_y;
    if (ball_pos + PADDING < 0) {
        ball_speed_y = -ball_speed_y;
    }
    if (ball_pos + PADDING + 20 >= HEIGHT) {
        ball_speed_y = -ball_speed_y;
        ball_pos -= 20;
    }
}

void draw_paddle() {
    printf("Paddle at %d\n", paddle_pos);
}

void draw_ball() {
    printf("Ball at %d\n", ball_pos);
}

int main() {
    printf("Welcome to Pong!\n");
    srand(time(NULL));

    while (1) {
        move_paddle(rand() % 2);
        update_ball();
        draw_paddle();
        draw_ball();
        printf("\n");
    }

    return 0;
}