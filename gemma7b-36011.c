//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5

typedef struct Paddle {
    int x;
    int y;
    int dx;
    int dy;
} Paddle;

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

Paddle player1;
Paddle player2;
Ball ball;

void initialize() {
    player1.x = 0;
    player1.y = MAX_PADDLE_SIZE - 1;
    player1.dx = 0;
    player1.dy = -1;

    player2.x = MAX_PADDLE_SIZE - 1;
    player2.y = 0;
    player2.dx = 0;
    player2.dy = 1;

    ball.x = MAX_BALL_SIZE / 2;
    ball.y = MAX_BALL_SIZE / 2;
    ball.dx = 1;
    ball.dy = 1;
}

void move_paddle(Paddle *paddle, int direction) {
    switch (direction) {
        case 0:
            paddle->dy = -1;
            break;
        case 1:
            paddle->dy = 1;
            break;
        default:
            paddle->dy = 0;
            break;
    }
}

void move_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x >= MAX_PADDLE_SIZE - 1) {
        ball.dx = -1;
    } else if (ball.x <= 0) {
        ball.dx = 1;
    }

    if (ball.y >= MAX_BALL_SIZE - 1) {
        ball.dy = -1;
    } else if (ball.y <= 0) {
        ball.dy = 1;
    }
}

int main() {
    initialize();

    while (1) {
        move_paddle(&player1, 0);
        move_paddle(&player2, 1);
        move_ball();

        printf("Player 1: (%d, %d)\n", player1.x, player1.y);
        printf("Player 2: (%d, %d)\n", player2.x, player2.y);
        printf("Ball: (%d, %d)\n", ball.x, ball.y);

        if (ball.x == player1.x && ball.y == player1.y) {
            printf("Player 1 won!\n");
            break;
        } else if (ball.x == player2.x && ball.y == player2.y) {
            printf("Player 2 won!\n");
            break;
        }
    }

    return 0;
}