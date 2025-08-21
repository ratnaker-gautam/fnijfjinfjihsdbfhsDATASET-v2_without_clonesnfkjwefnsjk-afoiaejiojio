//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SPEED 5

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

Paddle player1, player2;
Ball ball;

void initialize() {
    player1.x = MAX_PADDLE_SIZE / 2;
    player1.y = 0;
    player1.dx = 0;
    player1.dy = MAX_PADDLE_SIZE - 1;

    player2.x = MAX_PADDLE_SIZE / 2;
    player2.y = MAX_PADDLE_SIZE - 1;
    player2.dx = 0;
    player2.dy = -MAX_PADDLE_SIZE - 1;

    ball.x = MAX_PADDLE_SIZE / 2;
    ball.y = MAX_PADDLE_SIZE / 2;
    ball.dx = rand() % MAX_BALL_SPEED;
    ball.dy = rand() % MAX_BALL_SPEED;
}

void move_paddle(Paddle *paddle, int direction) {
    switch (direction) {
        case 0:
            paddle->dy--;
            break;
        case 1:
            paddle->dy++;
            break;
    }

    if (paddle->y < 0) {
        paddle->y = 0;
    } else if (paddle->y > MAX_PADDLE_SIZE - 1) {
        paddle->y = MAX_PADDLE_SIZE - 1;
    }
}

void move_ball() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x < 0) {
        ball.dx *= -1;
    } else if (ball.x > MAX_PADDLE_SIZE - 1) {
        ball.dx *= -1;
    }

    if (ball.y < 0) {
        ball.dy *= -1;
    } else if (ball.y > MAX_PADDLE_SIZE - 1) {
        ball.dy *= -1;
    }
}

void check_collision() {
    if (ball.x + ball.dx * 0.05 >= player1.x && ball.x + ball.dx * 0.05 <= player1.x + MAX_PADDLE_SIZE) {
        if (ball.y + ball.dy * 0.05 >= player1.y && ball.y + ball.dy * 0.05 <= player1.y + MAX_PADDLE_SIZE) {
            ball.dx *= -1;
        }
    } else if (ball.x - ball.dx * 0.05 <= player2.x && ball.x - ball.dx * 0.05 >= player2.x) {
        if (ball.y + ball.dy * 0.05 >= player2.y && ball.y + ball.dy * 0.05 <= player2.y + MAX_PADDLE_SIZE) {
            ball.dx *= -1;
        }
    }
}

int main() {
    initialize();

    while (1) {
        move_paddle(&player1, 0);
        move_paddle(&player2, 1);
        move_ball();
        check_collision();

        // Display the game state
        printf("Ball: (%d, %d)\n", ball.x, ball.y);
        printf("Paddle 1: (%d, %d)\n", player1.x, player1.y);
        printf("Paddle 2: (%d, %d)\n", player2.x, player2.y);

        if (ball.x == player1.x || ball.x == player2.x) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}