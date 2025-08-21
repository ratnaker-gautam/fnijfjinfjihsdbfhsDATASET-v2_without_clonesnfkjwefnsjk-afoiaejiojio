//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_SIZE 1000

struct particle {
    float x;
    float y;
    float vx;
    float vy;
};

struct simulation {
    struct particle particles[100];
    int num_particles;
};

void init_simulation(struct simulation *s) {
    int i;
    for (i = 0; i < 100; i++) {
        s->particles[i].x = (float)rand() / RAND_MAX * WORLD_SIZE;
        s->particles[i].y = (float)rand() / RAND_MAX * WORLD_SIZE;
        s->particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        s->particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }
    s->num_particles = 100;
}

void update_particles(struct simulation *s, float dt) {
    int i;
    for (i = 0; i < s->num_particles; i++) {
        float grav_force = GRAVITY * s->particles[i].vx;
        s->particles[i].vx += grav_force;
        s->particles[i].vy += grav_force;
        s->particles[i].x += s->particles[i].vx * dt;
        s->particles[i].y += s->particles[i].vy * dt;
    }
}

void draw_particles(struct simulation *s) {
    int i;
    for (i = 0; i < s->num_particles; i++) {
        printf("Particle %d: (%.2f, %.2f) velocity (%.2f, %.2f)\n", i, s->particles[i].x, s->particles[i].y, s->particles[i].vx, s->particles[i].vy);
    }
}

int main() {
    struct simulation s;
    init_simulation(&s);

    while (1) {
        update_particles(&s, 0.01);
        draw_particles(&s);
        sleep(1);
    }

    return 0;
}