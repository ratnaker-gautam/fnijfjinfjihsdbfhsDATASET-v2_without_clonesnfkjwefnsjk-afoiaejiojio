//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 5
#define BALL_SIZE 2

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void draw(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball->y && j == ball->x) {
                printf("O");
            } else if (i >= paddle1->y && i < paddle1->y + PADDLE_WIDTH && j == paddle1->x) {
                printf("|");
            } else if (i >= paddle2->y && i < paddle2->y + PADDLE_WIDTH && j == paddle2->x) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_ball(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x < 0 || ball->x >= WIDTH) {
        ball->dx = -ball->dx;
    }

    if (ball->y < 0 || ball->y >= HEIGHT) {
        ball->dy = -ball->dy;
    }

    if (ball->x == paddle1->x + PADDLE_WIDTH && ball->y >= paddle1->y && ball->y < paddle1->y + PADDLE_WIDTH) {
        ball->dx = -ball->dx;
    }

    if (ball->x == paddle2->x - BALL_SIZE && ball->y >= paddle2->y && ball->y < paddle2->y + PADDLE_WIDTH) {
        ball->dx = -ball->dx;
    }
}

void move_paddle1(Paddle *paddle1) {
    char c = getchar();

    if (c == 'w' && paddle1->y > 0) {
        paddle1->y--;
    } else if (c == 's' && paddle1->y < HEIGHT - PADDLE_WIDTH) {
        paddle1->y++;
    }
}

void move_paddle2(Paddle *paddle2, Ball *ball) {
    if (ball->dx > 0) {
        if (paddle2->y > 0 && ball->y < paddle2->y) {
            paddle2->y--;
        } else if (paddle2->y < HEIGHT - PADDLE_WIDTH && ball->y > paddle2->y) {
            paddle2->y++;
        }
    } else {
        if (ball->dy > 0) {
            if (paddle2->y > 0 && ball->y < paddle2->y) {
                paddle2->y--;
            }
        } else if (ball->dy < 0) {
            if (paddle2->y < HEIGHT - PADDLE_WIDTH && ball->y > paddle2->y) {
                paddle2->y++;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    Paddle paddle1 = {0, HEIGHT / 2 - PADDLE_WIDTH / 2};
    Paddle paddle2 = {WIDTH - 1, HEIGHT / 2 - PADDLE_WIDTH / 2};

    while (1) {
        draw(&ball, &paddle1, &paddle2);

        move_ball(&ball, &paddle1, &paddle2);
        move_paddle1(&paddle1);
        move_paddle2(&paddle2, &ball);

        if (ball.x < 0 || ball.x >= WIDTH) {
            printf("Game over! Player %s wins!\n", ball.x < 0 ? "1" : "2");
            break;
        }
    }

    return 0;
}