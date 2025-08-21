//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WINDOW_WIDTH 80
#define WINDOW_HEIGHT 25
#define BALL_RADIUS 3
#define FLOOR_HEIGHT 22
#define GRAVITY 0.5

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} Ball;

void print_screen(Ball ball) {
    for (int y = 0; y < WINDOW_HEIGHT; ++y) {
        for (int x = 0; x < WINDOW_WIDTH; ++x) {
            if (x == ball.x && y == ball.y)
                printf("O");
            else {
                if (y >= FLOOR_HEIGHT)
                    printf("#");
                else
                    printf(".");
            }
        }
        printf("\n");
    }
}

void update_ball(Ball *ball) {
    ball->vy += GRAVITY;
    ball->x += ball->vx;
    ball->y += ball->vy;

    if (ball->y > WINDOW_HEIGHT || ball->y < 0) {
        ball->vy *= -1;
        ball->y = (ball->y < 0) ? 0 : WINDOW_HEIGHT;
    }

    if (ball->x < 0 || ball->x > WINDOW_WIDTH - 2 * BALL_RADIUS) {
        ball->vx *= -1;
        ball->x = (ball->x < 0) ? BALL_RADIUS : WINDOW_WIDTH - BALL_RADIUS;
    }
}

int main() {
    srand(time(NULL));

    Ball ball;
    ball.x = WINDOW_WIDTH / 2;
    ball.y = WINDOW_HEIGHT / 2;
    ball.vx = rand() % 5 + 3;
    ball.vy = rand() % 5 - 2;

    while (1) {
        system("clear"); // or cls for Windows
        print_screen(ball);
        update_ball(&ball);
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}