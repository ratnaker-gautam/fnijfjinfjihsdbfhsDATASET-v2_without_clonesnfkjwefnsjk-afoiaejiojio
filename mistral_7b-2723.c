//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.1415926535897932384626433832795
#define N 100
#define WIDTH 80
#define HEIGHT 25
#define FPS 30
#define DELTA_T 1.0 / FPS

typedef struct {
    float x, y, vx, vy;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = rand() % 10 + 1;
        particles[i].vy = rand() % 5 + 1;
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * DELTA_T;
        particles[i].y += particles[i].vy * DELTA_T;

        particles[i].vy += 0.1 * sin(particles[i].x * PI / WIDTH);

        if (particles[i].y > HEIGHT) {
            particles[i].y = -10;
            particles[i].vx = rand() % 10 + 1;
            particles[i].vy = rand() % 5 + 1;
        }
    }
}

void draw_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        printf("\033[%d;%dH%s", particles[i].y, particles[i].x, "*");
    }
}

int main() {
    srand(time(NULL));

    Particle particles[N];

    init_particles(particles);

    clock_t last = clock();

    while (1) {
        update_particles(particles);
        draw_particles(particles);
        fflush(stdout);

        clock_t now = clock();
        float elapsed = (now - last) / (float) CLOCKS_PER_SEC;

        if (elapsed < DELTA_T) {
            usleep(DELTA_T * (1.0 / elapsed) * 1000000);
        }

        last = now;
    }

    return 0;
}