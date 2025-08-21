//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: modular
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_SIZE 20
#define BALL_SIZE 5
#define PADDLE_SIZE 10

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct Paddle {
    int x;
    int y;
    int dx;
    int dy;
} Paddle;

void initialize_game(Ball *ball, Paddle *paddle) {
    ball->x = MAP_SIZE / 2;
    ball->y = MAP_SIZE - BALL_SIZE - 1;
    ball->dx = 1;
    ball->dy = -1;

    paddle->x = 0;
    paddle->y = MAP_SIZE - PADDLE_SIZE - 1;
    paddle->dx = 0;
    paddle->dy = 0;
}

void update_ball(Ball *ball) {
    ball->x += ball->dx * 0.05;
    ball->y += ball->dy * 0.05;

    if (ball->x >= MAP_SIZE - BALL_SIZE || ball->x <= 0) {
        ball->dx *= -1;
    }

    if (ball->y >= MAP_SIZE - BALL_SIZE || ball->y <= 0) {
        ball->dy *= -1;
    }
}

void update_paddle(Paddle *paddle) {
    paddle->x += paddle->dx * 0.05;

    if (paddle->x >= MAP_SIZE - PADDLE_SIZE || paddle->x <= 0) {
        paddle->dx *= -1;
    }
}

void draw_map(Ball *ball, Paddle *paddle) {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == ball->x && y == ball->y) {
                printf("O ");
            } else if (x == paddle->x && y == paddle->y) {
                printf("P ");
            } else {
                printf(". ");
            }
        }

        printf("\n");
    }
}

int main() {
    Ball ball;
    Paddle paddle;

    initialize_game(&ball, &paddle);

    while (1) {
        update_ball(&ball);
        update_paddle(&paddle);
        draw_map(&ball, &paddle);

        if (ball.x == paddle.x && ball.y == paddle.y) {
            printf("Game Over!");
            break;
        }

        sleep(1);
    }

    return 0;
}