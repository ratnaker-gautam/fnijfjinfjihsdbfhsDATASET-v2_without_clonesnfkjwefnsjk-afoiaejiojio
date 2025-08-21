//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define PI 3.14159265

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
    double radius;
} Particle;

Particle particles[100];
int num_particles;

void init_particles() {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = (double)rand() / RAND_MAX * WIDTH;
        particles[i].y = (double)rand() / RAND_MAX * HEIGHT;
        particles[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].mass = (double)rand() / RAND_MAX * 10 + 1;
        particles[i].radius = sqrt(particles[i].mass) * 2;
    }
}

void update_particles() {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        if (particles[i].x < 0 || particles[i].x > WIDTH) {
            particles[i].vx *= -1;
        }
        if (particles[i].y < 0 || particles[i].y > HEIGHT) {
            particles[i].vy *= -1;
        }

        for (int j = i + 1; j < num_particles; j++) {
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dist = sqrt(dx * dx + dy * dy);

            if (dist < particles[i].radius + particles[j].radius) {
                double overlap = particles[i].radius + particles[j].radius - dist;
                double nx = dx / dist;
                double ny = dy / dist;

                particles[i].x += nx * overlap / 2;
                particles[i].y += ny * overlap / 2;
                particles[j].x -= nx * overlap / 2;
                particles[j].y -= ny * overlap / 2;

                double m1 = particles[i].mass;
                double m2 = particles[j].mass;
                double v1x = particles[i].vx;
                double v1y = particles[i].vy;
                double v2x = particles[j].vx;
                double v2y = particles[j].vy;

                double v1x_new = (v1x * (m1 - m2) + 2 * m2 * v2x) / (m1 + m2);
                double v1y_new = (v1y * (m1 - m2) + 2 * m2 * v2y) / (m1 + m2);
                double v2x_new = (v2x * (m2 - m1) + 2 * m1 * v1x) / (m1 + m2);
                double v2y_new = (v2y * (m2 - m1) + 2 * m1 * v1y) / (m1 + m2);

                particles[i].vx = v1x_new;
                particles[i].vy = v1y_new;
                particles[j].vx = v2x_new;
                particles[j].vy = v2y_new;
            }
        }
    }
}

void draw_particles() {
    for (int i = 0; i < num_particles; i++) {
        printf("%.2f %.2f %.2f\n", particles[i].x, particles[i].y, particles[i].radius);
    }
}

int main() {
    num_particles = 100;
    init_particles();

    while (1) {
        update_particles();
        draw_particles();
    }

    return 0;
}