//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 80
#define HEIGHT 40
#define BALL_RADIUS 10
#define TIME_STEP 0.01
#define GRAVITY 0.01

typedef struct {
    float x, y, vx, vy;
} particle;

particle ball;
int main() {
    float dx, dy, dx_old, dy_old;
    int i;

    ball.x = WIDTH / 2.0;
    ball.y = HEIGHT - BALL_RADIUS;
    ball.vx = 5.0;
    ball.vy = 0.0;

    for (i = 0; i < 100000; i++) {
        dx = ball.vx * TIME_STEP;
        dy = ball.vy * TIME_STEP;

        dx_old = ball.x;
        dy_old = ball.y;

        ball.x += dx;
        ball.y += dy;

        ball.vx += GRAVITY * TIME_STEP;

        // Bounce off left wall
        if (ball.x - BALL_RADIUS < 0) {
            ball.x = -BALL_RADIUS;
            ball.vx = fabs(ball.vx);
        }

        // Bounce off right wall
        if (ball.x + BALL_RADIUS > WIDTH) {
            ball.x = WIDTH - BALL_RADIUS;
            ball.vx = -fabs(ball.vx);
        }

        // Bounce off top wall
        if (ball.y + BALL_RADIUS > HEIGHT) {
            ball.y = HEIGHT - BALL_RADIUS;
            ball.vy = -fabs(ball.vy);
        }

        // Bounce off bottom wall
        if (ball.y - BALL_RADIUS < 0) {
            ball.y = BALL_RADIUS;
            ball.vy = -(ball.vy + GRAVITY * TIME_STEP);
        }

        printf("Ball position: (%f, %f)\n", ball.x, ball.y);
        printf("Ball velocity: (%f, %f)\n", ball.vx, ball.vy);
        printf("\n");

        // Verlet integration
        ball.x += 0.5 * (dx_old + dx);
        ball.y += 0.5 * (dy_old + dy);
    }

    return 0;
}