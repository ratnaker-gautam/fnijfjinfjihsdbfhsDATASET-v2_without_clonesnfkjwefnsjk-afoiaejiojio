//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 11
#define PADDLE_SIZE 5

typedef struct Paddle {
    int x;
    int y;
    int dx;
    int dy;
} Paddle;

Paddle p1;
Paddle p2;

void initialize_paddles() {
    p1.x = 0;
    p1.y = BOARD_SIZE - PADDLE_SIZE;
    p1.dx = 1;
    p1.dy = 0;

    p2.x = BOARD_SIZE - PADDLE_SIZE;
    p2.y = 0;
    p2.dx = -1;
    p2.dy = 0;
}

void update_paddles() {
    p1.x += p1.dx * 0.01;
    p1.y += p1.dy * 0.01;

    p2.x += p2.dx * 0.01;
    p2.y += p2.dy * 0.01;
}

int main() {
    initialize_paddles();

    while (1) {
        update_paddles();

        // Check if the paddles need to move
        if (p1.x + PADDLE_SIZE >= BOARD_SIZE || p1.x <= 0) {
            p1.dx *= -1;
        }

        if (p2.x + PADDLE_SIZE >= BOARD_SIZE || p2.x <= 0) {
            p2.dx *= -1;
        }

        // Check if the paddles have collided
        if (p1.x >= p2.x && p1.x <= p2.x + PADDLE_SIZE && p1.y == p2.y) {
            p1.dx *= -1;
            p2.dx *= -1;
        }
    }

    return 0;
}