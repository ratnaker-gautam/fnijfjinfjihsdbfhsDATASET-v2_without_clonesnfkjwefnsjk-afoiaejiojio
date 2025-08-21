//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define PADDLE_SIZE 10

typedef struct Paddle {
    int x;
    int y;
    int dx;
    int dy;
} Paddle;

Paddle p1, p2;

void initialize() {
    p1.x = WIDTH / 2 - PADDLE_SIZE / 2;
    p1.y = HEIGHT - PADDLE_SIZE - 1;
    p1.dx = 0;
    p1.dy = -1;

    p2.x = WIDTH / 2 + PADDLE_SIZE / 2;
    p2.y = 0;
    p2.dx = 0;
    p2.dy = 1;
}

void update() {
    p1.x += p1.dx * 0.05;
    p1.y += p1.dy * 0.05;

    p2.x += p2.dx * 0.05;
    p2.y += p2.dy * 0.05;
}

void draw() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == p1.x && y == p1.y) {
                printf("P");
            } else if (x == p2.x && y == p2.y) {
                printf("P");
            } else if (x == 0 && y == 0) {
                printf("|");
            } else if (x == WIDTH - 1 && y == 0) {
                printf("|");
            } else {
                printf(".");
            }
        }

        printf("\n");
    }
}

int main() {
    initialize();

    srand(time(NULL));

    while (1) {
        update();
        draw();

        if (p1.y >= HEIGHT - PADDLE_SIZE - 1) {
            p1.dy = -1;
        } else if (p1.y <= 0) {
            p1.dy = 1;
        }

        if (p2.y >= HEIGHT - PADDLE_SIZE - 1) {
            p2.dy = -1;
        } else if (p2.y <= 0) {
            p2.dy = 1;
        }

        if (p1.x == p2.x) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}