//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 10

#define BALL_SIZE 5

struct paddle {
    int x;
    int y;
    int dx;
    int dy;
};

struct ball {
    int x;
    int y;
    int dx;
    int dy;
};

void initialize(struct paddle *paddle, struct ball *ball) {
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->y = HEIGHT - PADDLE_HEIGHT - 1;
    paddle->dx = 0;
    paddle->dy = -1;

    ball->x = WIDTH / 2 - BALL_SIZE / 2;
    ball->y = HEIGHT / 2 - BALL_SIZE / 2;
    ball->dx = rand() % 2 ? 1 : -1;
    ball->dy = -1;
}

void move_paddle(struct paddle *paddle) {
    if (paddle->y < 0) {
        paddle->y = 0;
    } else if (paddle->y > HEIGHT - PADDLE_HEIGHT - 1) {
        paddle->y = HEIGHT - PADDLE_HEIGHT - 1;
    } else {
        paddle->y += paddle->dy;
    }
}

void move_ball(struct ball *ball) {
    ball->x += ball->dx * 0.05;
    ball->y += ball->dy * 0.05;

    if (ball->x < 0) {
        ball->dx = 1;
    } else if (ball->x > WIDTH - BALL_SIZE) {
        ball->dx = -1;
    }

    if (ball->y < 0) {
        ball->dy = 1;
    } else if (ball->y > HEIGHT - BALL_SIZE) {
        ball->dy = -1;
    }
}

int main() {
    struct paddle paddle;
    struct ball ball;

    initialize(&paddle, &ball);

    while (1) {
        move_paddle(&paddle);
        move_ball(&ball);

        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}