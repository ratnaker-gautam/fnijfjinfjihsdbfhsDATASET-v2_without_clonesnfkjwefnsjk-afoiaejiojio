//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 1000
#define HEIGHT 1000
#define G 6.674e-11

typedef struct {
    double x, y, vx, vy, m;
} body;

body bodies[100];
int num_bodies;

void add_body(double x, double y, double vx, double vy, double m) {
    bodies[num_bodies].x = x;
    bodies[num_bodies].y = y;
    bodies[num_bodies].vx = vx;
    bodies[num_bodies].vy = vy;
    bodies[num_bodies].m = m;
    num_bodies++;
}

void update(double dt) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dr = sqrt(dx * dx + dy * dy);
            double force = G * bodies[i].m * bodies[j].m / (dr * dr);
            double fx = force * dx / dr;
            double fy = force * dy / dr;
            bodies[i].vx += dt * fx / bodies[i].m;
            bodies[i].vy += dt * fy / bodies[i].m;
            bodies[j].vx -= dt * fx / bodies[j].m;
            bodies[j].vy -= dt * fy / bodies[j].m;
        }
    }
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += dt * bodies[i].vx;
        bodies[i].y += dt * bodies[i].vy;
    }
}

void draw() {
    for (int i = 0; i < num_bodies; i++) {
        printf("%.2f %.2f\n", bodies[i].x, bodies[i].y);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 100; i++) {
        add_body(rand() % WIDTH, rand() % HEIGHT, 0, 0, rand() % 10 + 1);
    }
    for (int i = 0; i < 10000; i++) {
        update(0.01);
        draw();
    }
    return 0;
}