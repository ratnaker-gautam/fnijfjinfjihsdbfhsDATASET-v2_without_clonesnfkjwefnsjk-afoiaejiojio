//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SPEED_FACTOR 10
#define GRAVITY 9.8
#define PLANET_RADIUS 1000

struct particle {
    int x;
    int y;
    int velocityX;
    int velocityY;
};

struct planet {
    int x;
    int y;
    int radius;
};

void update_particles(struct particle *particles, int num_particles, struct planet *planet) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].velocityX += SPEED_FACTOR * (particles[i].x - planet->x);
        particles[i].velocityY += SPEED_FACTOR * (particles[i].y - planet->y);
        particles[i].x += particles[i].velocityX;
        particles[i].y += particles[i].velocityY;
        if (particles[i].x < planet->x) {
            particles[i].x = planet->x;
            particles[i].velocityX = -SPEED_FACTOR * (particles[i].x - planet->x);
        } else if (particles[i].x > planet->x + planet->radius) {
            particles[i].x = planet->x + planet->radius;
            particles[i].velocityX = -SPEED_FACTOR * (particles[i].x - planet->x - planet->radius);
        }
        if (particles[i].y < planet->y) {
            particles[i].y = planet->y;
            particles[i].velocityY = -SPEED_FACTOR * (particles[i].y - planet->y);
        } else if (particles[i].y > planet->y + planet->radius) {
            particles[i].y = planet->y + planet->radius;
            particles[i].velocityY = -SPEED_FACTOR * (particles[i].y - planet->y - planet->radius);
        }
    }
}

void draw_particles(struct particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%d, %d)\n", i, particles[i].x, particles[i].y);
    }
}

void draw_planet(struct planet *planet) {
    printf("Planet: (%d, %d) with radius %d\n", planet->x, planet->y, planet->radius);
}

int main() {
    int num_particles = 10;
    struct particle particles[num_particles];
    struct planet planet = {100, 100, 50};

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % (planet.x - 10) + 10;
        particles[i].y = rand() % (planet.y - 10) + 10;
        particles[i].velocityX = rand() % 5 - 2;
        particles[i].velocityY = rand() % 5 - 2;
    }

    update_particles(particles, num_particles, &planet);
    draw_particles(particles, num_particles);
    draw_planet(&planet);

    return 0;
}