//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define GRAVITY 0.0098
#define DRAG_COEFFICIENT 0.01
#define INITIAL_VELOCITY 15.0
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

typedef struct {
    double x, y, vx, vy;
} projectile;

void update(projectile *p, double elapsed_time) {
    double dx, dy;

    // Update velocity due to gravity and air resistance
    dy = p->vy + GRAVITY;
    p->vy += dy * (1 - DRAG_COEFFICIENT * fabs(dy));

    // Update position
    p->x += p->vx * elapsed_time;
    p->y += p->vy * elapsed_time;

    // Check for collision with ground or wall
    if (p->y > HEIGHT || p->y < 0) {
        p->y = 0;
        p->vx = 0;
        p->vy = 0;
    }
}

void print_projectile(projectile p, int x, int y) {
    printf("%c", (x + y * SCREEN_WIDTH + 2) % SCREEN_WIDTH + 48);
    printf(" %4.2f, %4.2f | %4.2f, %4.2f", p.x, p.y, p.vx, p.vy);
}

int main() {
    srand(time(NULL));
    projectile bullet;
    double elapsed_time = 0.0;
    int x = WIDTH / 2, y = HEIGHT - 1;

    bullet.x = x;
    bullet.y = y;
    bullet.vx = INITIAL_VELOCITY * cos(M_PI / 4);
    bullet.vy = INITIAL_VELOCITY * sin(M_PI / 4);

    printf("X\tY\tVx\tVy\n");
    while (1) {
        update(&bullet, elapsed_time);
        print_projectile(bullet, x, y);
        x = bullet.x;
        y = bullet.y;

        elapsed_time += 0.01;
        usleep(100000); // Sleep for 100ms

        int c = getchar();
        if (c == 'q' || c == 'Q') {
            break;
        }
    }

    return 0;
}