//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 100
#define WIDTH 80
#define HEIGHT 20

typedef struct {
    double x, y, vx, vy, mass;
} Particle;

void update(Particle* p) {
    double ax = p->vx / p->mass;
    double ay = p->vy / p->mass;

    p->x += p->vx;
    p->y += p->vy;

    p->vx += ax;
    p->vy += ay;
}

void render(Particle p, char* buffer) {
    int x = (int)(p.x * WIDTH / 10.0);
    int y = (int)(HEIGHT - p.y * HEIGHT / 10.0);

    buffer[y * WIDTH + x] = '*';
}

void simulate(Particle* particles, char* buffer) {
    for (int i = 0; i < N; i++) {
        update(&particles[i]);
        render(particles[i], buffer);
    }
}

int main() {
    Particle particles[N];
    char buffer[WIDTH * HEIGHT];

    for (int i = 0; i < N; i++) {
        particles[i].x = (double)rand() / RAND_MAX * 10.0;
        particles[i].y = (double)rand() / RAND_MAX * 10.0;
        particles[i].vx = (double)rand() / RAND_MAX * 2.0 - 1.0;
        particles[i].vy = (double)rand() / RAND_MAX * 2.0 - 1.0;
        particles[i].mass = 1.0;
    }

    for (int i = 0; i < 1000; i++) {
        simulate(particles, buffer);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(buffer[y * WIDTH + x]);
        }
        putchar('\n');
    }

    return 0;
}