//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 80
#define HEIGHT 20
#define BALL_RADIUS 1
typedef struct {
    int x, y;
    double vx, vy;
} Ball;
Ball balls[10];
void draw_ball(int x, int y) {
    int i, j;
    for (i = -BALL_RADIUS; i <= BALL_RADIUS; i++) {
        for (j = -BALL_RADIUS; j <= BALL_RADIUS; j++) {
            if (i * i + j * j > BALL_RADIUS * BALL_RADIUS) {
                putchar('#');
            } else {
                putchar('.');
            }
        }
        putchar('\n');
    }
    putchar('o');
    putchar('\n');
}
void update_ball(Ball *ball) {
    ball->vy += 0.1;
    ball->x += ball->vx;
    ball->y += ball->vy;
    if (ball->y < 0 || ball->y > HEIGHT - 1) {
        ball->vy = -ball->vy;
    }
    if (ball->x < 0 || ball->x > WIDTH - 1) {
        ball->vx = -ball->vx;
    }
}
int main() {
    int i;
    for (i = 0; i < 10; i++) {
        balls[i].x = WIDTH / 2;
        balls[i].y = HEIGHT / 2;
        balls[i].vx = (double) rand() / RAND_MAX * 2 - 1;
        balls[i].vy = (double) rand() / RAND_MAX * 2 - 1;
    }
    while (1) {
        system("clear"); // or cls for Windows
        for (i = 0; i < 10; i++) {
            draw_ball(balls[i].x, balls[i].y);
            update_ball(&balls[i]);
        }
        usleep(10000); // sleep for 10 milliseconds
    }
    return 0;
}