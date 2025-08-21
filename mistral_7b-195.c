//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y, vx, vy;
    int state;
} Ball;

#define STATE_GROUND 0
#define STATE_FLYING 1
#define STATE_RESTING 2

void update(Ball *ball) {
    switch (ball->state) {
        case STATE_GROUND:
            ball->vy = 0;
            ball->state = STATE_RESTING;
            break;
        case STATE_FLYING:
            ball->vx += 0.01 * (1 - pow(ball->vx, 2) - pow(ball->vy, 2));
            ball->vy += 0.02;
            break;
        case STATE_RESTING:
            if (ball->vy > 0.05) {
                ball->state = STATE_FLYING;
            }
            break;
    }

    ball->x += ball->vx;
    ball->y += ball->vy;
}

int main() {
    Ball ball = {0, 0, 0, 0, STATE_GROUND};

    srand(time(NULL));

    while (1) {
        update(&ball);

        printf("x: %.2f, y: %.2f, vx: %.2f, vy: %.2f, state: %d\n", ball.x, ball.y, ball.vx, ball.vy, ball.state);

        if (ball.y > 5 || ball.y < -5) {
            ball.state = STATE_GROUND;
            ball.x = rand() % 10 + 5;
        }

        sleep(0.01);
    }

    return 0;
}