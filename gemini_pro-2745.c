//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 25

typedef struct {
    double x, y;
    double vx, vy;
    double m;
    char c;
} particle;

particle particles[100];
int num_particles;

void init_particles() {
    num_particles = 0;
    for (int i = 0; i < 100; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = (rand() % 2000 - 1000) / 1000.0;
        particles[i].vy = (rand() % 2000 - 1000) / 1000.0;
        particles[i].m = rand() % 100 + 1;
        particles[i].c = rand() % 26 + 'a';
        num_particles++;
    }
}

void update_particles() {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].x < 0 || particles[i].x >= WIDTH) {
            particles[i].vx = -particles[i].vx;
        }
        if (particles[i].y < 0 || particles[i].y >= HEIGHT) {
            particles[i].vy = -particles[i].vy;
        }

        for (int j = i + 1; j < num_particles; j++) {
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dist = sqrt(dx * dx + dy * dy);

            if (dist < particles[i].m + particles[j].m) {
                double nx = dx / dist;
                double ny = dy / dist;

                double v1x = particles[i].vx - particles[j].vx;
                double v1y = particles[i].vy - particles[j].vy;
                double v2x = particles[j].vx - particles[i].vx;
                double v2y = particles[j].vy - particles[i].vy;

                double t = (v1x * nx + v1y * ny) / (nx * nx + ny * ny);
                double t2 = (v2x * nx + v2y * ny) / (nx * nx + ny * ny);

                double m1 = particles[i].m;
                double m2 = particles[j].m;

                particles[i].vx = v1x - t * m2 * nx;
                particles[i].vy = v1y - t * m2 * ny;
                particles[j].vx = v2x + t * m1 * nx;
                particles[j].vy = v2y + t * m1 * ny;
            }
        }
    }
}

void draw_particles() {
    for (int i = 0; i < num_particles; i++) {
        printf("%c", particles[i].c);
    }
}

int main() {
    srand(time(NULL));

    init_particles();

    while (1) {
        update_particles();
        draw_particles();
        printf("\n");
    }

    return 0;
}