//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define BOX_WIDTH 50.0
#define BOX_HEIGHT 20.0
#define BALL_RADIUS 5.0
#define GRAVITY 9.81

typedef struct {
    double x, y, vx, vy;
} Vector;

Vector box = {BOX_WIDTH / 2, BOX_HEIGHT / 2, 0, 0};
Vector ball = {BOX_WIDTH / 2, BOX_HEIGHT / 2, 3.0, 1.0};

void update_ball() {
    double dx, dy;

    ball.vx += 0.05;
    ball.vy += GRAVITY;

    dx = ball.x - box.x;
    dy = ball.y - box.y;

    if (dx > BOX_WIDTH / 2 + BALL_RADIUS) {
        ball.vx = -fabs(ball.vx);
    } else if (dx < -(BOX_WIDTH / 2 + BALL_RADIUS)) {
        ball.vx = fabs(ball.vx);
    }

    if (dy > BOX_HEIGHT / 2 + BALL_RADIUS) {
        ball.vy = -fabs(ball.vy);
        ball.y -= 2 * BALL_RADIUS;
    }

    ball.x += ball.vx;
    ball.y += ball.vy;
}

void print_state() {
    printf("Box: (%.2f, %.2f)\n", box.x, box.y);
    printf("Ball: (%.2f, %.2f) vx: %.2f vy: %.2f\n", ball.x, ball.y, ball.vx, ball.vy);
}

int main() {
    srand(time(NULL));
    double elapsed = 0.0;

    while (elapsed < 10.0) {
        update_ball();
        print_state();
        elapsed += 0.01;
        sleep(0.01);
    }

    return 0;
}