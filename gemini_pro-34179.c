//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BALL_SPEED 1

struct ball {
    int x, y;
    int dx, dy;
};

struct paddle {
    int x, y;
    int height;
};

void draw(struct ball *ball, struct paddle *paddle1, struct paddle *paddle2) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("#");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else if (i == ball->y && j == ball->x) {
                printf("O");
            } else if (i >= paddle1->y && i < paddle1->y + paddle1->height && j == paddle1->x) {
                printf("|");
            } else if (i >= paddle2->y && i < paddle2->y + paddle2->height && j == paddle2->x) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update(struct ball *ball, struct paddle *paddle1, struct paddle *paddle2) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x <= 0) {
        ball->dx = -ball->dx;
    } else if (ball->x >= WIDTH - 1) {
        ball->dx = -ball->dx;
    }

    if (ball->y <= 0) {
        ball->dy = -ball->dy;
    } else if (ball->y >= HEIGHT - 1) {
        ball->dy = -ball->dy;
    }

    if (ball->x == paddle1->x && ball->y >= paddle1->y && ball->y < paddle1->y + paddle1->height) {
        ball->dx = -ball->dx;
    } else if (ball->x == paddle2->x && ball->y >= paddle2->y && ball->y < paddle2->y + paddle2->height) {
        ball->dx = -ball->dx;
    }
}

int main() {
    struct ball ball;
    struct paddle paddle1;
    struct paddle paddle2;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = BALL_SPEED;
    ball.dy = BALL_SPEED;

    paddle1.x = 0;
    paddle1.y = HEIGHT / 2 - paddle1.height / 2;
    paddle1.height = 5;

    paddle2.x = WIDTH - 1;
    paddle2.y = HEIGHT / 2 - paddle2.height / 2;
    paddle2.height = 5;

    while (1) {
        draw(&ball, &paddle1, &paddle2);

        update(&ball, &paddle1, &paddle2);

        usleep(10000);
    }

    return 0;
}