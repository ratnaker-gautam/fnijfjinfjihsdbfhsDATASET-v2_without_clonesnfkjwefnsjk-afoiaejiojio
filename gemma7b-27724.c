//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 64
#define HEIGHT 32

#define PADDLE_WIDTH 8
#define PADDLE_HEIGHT 20

#define BALL_SIZE 5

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
    player1.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    player1.y = HEIGHT - PADDLE_HEIGHT - 10;
    player1.dx = 0;
    player1.dy = -1;

    player2.x = WIDTH / 2 + PADDLE_WIDTH / 2;
    player2.y = 10;
    player2.dx = 0;
    player2.dy = 1;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;
}

void update() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x + ball.dx * 0.05 > WIDTH - BALL_SIZE || ball.x + ball.dx * 0.05 < 0) {
        ball.dx *= -1;
    }

    if (ball.y + ball.dy * 0.05 > HEIGHT - BALL_SIZE || ball.y + ball.dy * 0.05 < 0) {
        ball.dy *= -1;
    }

    if (ball.x < player1.x) {
        player2.dx = -1;
    } else if (ball.x > player2.x) {
        player1.dx = 1;
    } else {
        player1.dx = player2.dx = 0;
    }
}

void draw() {
    system("clear");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == ball.x && y == ball.y) {
                printf("O ");
            } else if (x == player1.x && y == player1.y) {
                printf("P ");
            } else if (x == player2.x && y == player2.y) {
                printf("P ");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize();

    while (1) {
        update();
        draw();

        if (ball.y >= HEIGHT - BALL_SIZE) {
            printf("Player 2 won!");
            break;
        } else if (ball.y <= 0) {
            printf("Player 1 won!");
            break;
        }
    }

    return 0;
}