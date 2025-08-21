//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define BALL_RADIUS 2

typedef struct {
    int x, y;
    float dx, dy;
} Ball;

void updateBall(Ball *ball, float gravity) {
    ball->dx += 0.05 * (2 * BALL_RADIUS - ball->dx); // damping
    ball->dy += gravity;
    if (ball->y + BALL_RADIUS > SCREEN_HEIGHT || ball->y - BALL_RADIUS < 0) {
        ball->dy = -fabs(ball->dy);
    }
    ball->x += ball->dx;
    ball->y += ball->dy;
}

void clearScreen() {
    system("clear");
    printf("\033[H"); // for linux systems
}

void drawBall(int x, int y) {
    int i, j;

    for (i = y - BALL_RADIUS; i <= y + BALL_RADIUS; i++) {
        for (j = x - BALL_RADIUS; j <= x + BALL_RADIUS; j++) {
            if (i == y && j == x) {
                printf("#");
            } else if (i == y && (j >= x - BALL_RADIUS && j <= x + BALL_RADIUS)) {
                printf("o");
            } else if (j == x && i >= y - BALL_RADIUS && i <= y + BALL_RADIUS) {
                printf("o");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    Ball ball = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 0, 0 };
    float gravity = 0.1;
    int i;

    srand(time(NULL));

    while (1) {
        clearScreen();
        updateBall(&ball, gravity);
        drawBall(ball.x, ball.y);
        printf("\033[%d;%dHBall X: %d, Y: %d, DX: %.2f, DY: %.2f", ball.y, ball.x, ball.x, ball.y, ball.dx, ball.dy);
        fflush(stdout);
        fgetc(stdin);
    }

    return 0;
}