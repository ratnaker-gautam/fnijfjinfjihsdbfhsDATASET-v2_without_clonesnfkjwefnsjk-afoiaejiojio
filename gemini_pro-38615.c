//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int paddleA_y = 10;
int paddleB_y = 10;
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;
int ball_dx = 1;
int ball_dy = 1;

void draw() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                printf("#");
            } else if (x == ball_x && y == ball_y) {
                printf("O");
            } else if (x == 0 && y >= paddleA_y && y < paddleA_y + 4) {
                printf("|");
            } else if (x == WIDTH - 1 && y >= paddleB_y && y < paddleB_y + 4) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if (ball_x <= 0) {
        ball_dx = 1;
    } else if (ball_x >= WIDTH - 1) {
        ball_dx = -1;
    }

    if (ball_y <= 0) {
        ball_dy = 1;
    } else if (ball_y >= HEIGHT - 1) {
        ball_dy = -1;
    }

    if (ball_x == 0 && ball_y >= paddleA_y && ball_y < paddleA_y + 4) {
        ball_dx = 1;
    } else if (ball_x == WIDTH - 1 && ball_y >= paddleB_y && ball_y < paddleB_y + 4) {
        ball_dx = -1;
    }

    paddleB_y = ball_y - 2;
    if (paddleB_y < 0) {
        paddleB_y = 0;
    } else if (paddleB_y > HEIGHT - 4) {
        paddleB_y = HEIGHT - 4;
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        draw();
        update();
        usleep(100000);
    }

    return 0;
}