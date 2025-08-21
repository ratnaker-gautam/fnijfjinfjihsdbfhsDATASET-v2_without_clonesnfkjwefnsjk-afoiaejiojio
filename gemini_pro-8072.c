//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 10

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int dx, dy;
} Ball;

typedef struct {
    Point pos;
    int width;
} Paddle;

void init_game(Ball *ball, Paddle *paddle) {
    srand(time(NULL));

    ball->pos.x = WIDTH / 2;
    ball->pos.y = HEIGHT - 2;
    ball->dx = rand() % 4 + 1;
    ball->dy = -1;

    paddle->pos.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->pos.y = HEIGHT - 1;
    paddle->width = PADDLE_WIDTH;
}

void draw_game(Ball *ball, Paddle *paddle) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("=");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else if (ball->pos.x == j && ball->pos.y == i) {
                printf("o");
            } else if (paddle->pos.x <= j && j < paddle->pos.x + paddle->width && paddle->pos.y == i) {
                printf("-");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_game(Ball *ball, Paddle *paddle) {
    ball->pos.x += ball->dx;
    ball->pos.y += ball->dy;

    if (ball->pos.x <= 0 || ball->pos.x >= WIDTH - 1) {
        ball->dx *= -1;
    }

    if (ball->pos.y <= 0) {
        ball->dy *= -1;
    }

    if (ball->pos.y >= HEIGHT - 1) {
        if (ball->pos.x >= paddle->pos.x && ball->pos.x < paddle->pos.x + paddle->width) {
            ball->dy *= -1;
        } else {
            printf("Game over!\n");
            exit(0);
        }
    }
}

void handle_input(Paddle *paddle) {
    char input = getchar();

    switch (input) {
        case 'a':
            paddle->pos.x--;
            break;
        case 'd':
            paddle->pos.x++;
            break;
    }
}

int main() {
    Ball ball;
    Paddle paddle;

    init_game(&ball, &paddle);

    while (1) {
        draw_game(&ball, &paddle);
        update_game(&ball, &paddle);
        handle_input(&paddle);
    }

    return 0;
}