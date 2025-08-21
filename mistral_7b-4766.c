//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 80
#define HEIGHT 25
#define BALL_RADIUS 2
#define G 9.81

typedef struct {
    int x, y;
    float vx, vy;
} particle;

void draw_ball(int x, int y) {
    printf("\033[%d;%dH%c", y, x, 219);
}

void update_position(particle *p, float dt, float ax, float ay) {
    float old_x = p->x;
    float old_y = p->y;

    p->x += p->vx * dt + 0.5f * ax * dt * dt;
    p->y += p->vy * dt + 0.5f * ay * dt * dt;

    p->vx += ax * dt;
    p->vy += ay * dt;

    if (p->x < 0 || p->x >= WIDTH || p->y < 0 || p->y >= HEIGHT) {
        p->x = old_x;
        p->y = old_y;
        p->vx *= -1;
        p->vy *= -1;
    }
}

int main() {
    particle ball = {WIDTH / 2, HEIGHT / 2, 3, 3};
    float dt = 0.01f;
    float ax, ay;

    while (1) {
        system("clear");
        draw_ball(ball.x, ball.y);

        ax = 0;
        ay = -G;
        update_position(&ball, dt, ax, ay);
    }

    return 0;
}