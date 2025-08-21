//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 4

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int vel_x, vel_y;
} Ball;

typedef enum {
    LEFT,
    RIGHT
} Direction;

typedef struct {
    Point pos;
    Direction dir;
} Paddle;

void initialize_game(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    ball->pos.x = WIDTH / 2;
    ball->pos.y = HEIGHT / 2;
    ball->vel_x = 1;
    ball->vel_y = 1;

    paddle1->pos.x = 0;
    paddle1->pos.y = HEIGHT / 2;
    paddle1->dir = RIGHT;

    paddle2->pos.x = WIDTH - PADDLE_WIDTH;
    paddle2->pos.y = HEIGHT / 2;
    paddle2->dir = LEFT;
}

void draw_screen(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    system("clear");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball->pos.y && j == ball->pos.x) {
                printf("O");
            } else if (i >= paddle1->pos.y && i < paddle1->pos.y + PADDLE_WIDTH && j == paddle1->pos.x) {
                printf("|");
            } else if (i >= paddle2->pos.y && i < paddle2->pos.y + PADDLE_WIDTH && j == paddle2->pos.x) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_ball(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    ball->pos.x += ball->vel_x;
    ball->pos.y += ball->vel_y;

    if (ball->pos.x <= 0 || ball->pos.x >= WIDTH - 1) {
        ball->vel_x = -ball->vel_x;
    }

    if (ball->pos.y <= 0 || ball->pos.y >= HEIGHT - 1) {
        ball->vel_y = -ball->vel_y;
    }

    if (ball->pos.x == paddle1->pos.x + PADDLE_WIDTH &&
        ball->pos.y >= paddle1->pos.y &&
        ball->pos.y < paddle1->pos.y + PADDLE_WIDTH) {
        ball->vel_x = -ball->vel_x;
    } else if (ball->pos.x == paddle2->pos.x - 1 &&
               ball->pos.y >= paddle2->pos.y &&
               ball->pos.y < paddle2->pos.y + PADDLE_WIDTH) {
        ball->vel_x = -ball->vel_x;
    }
}

void update_paddle1(Paddle *paddle1) {
    char ch = getchar();

    switch (ch) {
        case 'w':
            if (paddle1->pos.y > 0) {
                paddle1->pos.y--;
            }
            break;
        case 's':
            if (paddle1->pos.y < HEIGHT - PADDLE_WIDTH) {
                paddle1->pos.y++;
            }
            break;
    }
}

void update_paddle2(Paddle *paddle2, Ball *ball) {
    if (ball->pos.x < WIDTH / 2) {
        if (paddle2->pos.y > ball->pos.y) {
            paddle2->pos.y--;
        } else if (paddle2->pos.y < ball->pos.y) {
            paddle2->pos.y++;
        }
    }
}

int main() {
    srand(time(NULL));

    Ball ball;
    Paddle paddle1, paddle2;

    initialize_game(&ball, &paddle1, &paddle2);

    while (1) {
        draw_screen(&ball, &paddle1, &paddle2);
        update_ball(&ball, &paddle1, &paddle2);
        update_paddle1(&paddle1);
        update_paddle2(&paddle2, &ball);

        usleep(100000);
    }

    return 0;
}