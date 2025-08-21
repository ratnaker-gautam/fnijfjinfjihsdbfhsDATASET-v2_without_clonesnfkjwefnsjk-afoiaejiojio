//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 50 // size of the simulation
#define PLANETS 10 // number of planets
#define STEPS 1000 // number of steps
#define G 6.674e-11 // gravitational constant

struct planet {
    double x, y, vx, vy, mass;
};

void init(struct planet *planets) {
    int i;
    for (i = 0; i < PLANETS; i++) {
        planets[i].x = (double)rand() / RAND_MAX * SIZE;
        planets[i].y = (double)rand() / RAND_MAX * SIZE;
        planets[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].mass = (double)rand() / RAND_MAX * 1000;
    }
}

void calc_forces(struct planet *planets, int num_planets) {
    int i, j;
    double dx, dy, dist;

    for (i = 0; i < num_planets; i++) {
        planets[i].vx += planets[i].mass * G / SIZE;
        planets[i].vy += planets[i].mass * G / SIZE;
    }

    for (i = 0; i < num_planets; i++) {
        for (j = i + 1; j < num_planets; j++) {
            dx = planets[j].x - planets[i].x;
            dy = planets[j].y - planets[i].y;
            dist = sqrt(dx * dx + dy * dy);
            if (dist < planets[i].mass + planets[j].mass) {
                double fx = G * planets[i].mass * planets[j].mass / (dist * dist);
                double fy = G * planets[i].mass * planets[j].mass / (dist * dist);
                planets[i].vx -= fx * dx / dist;
                planets[i].vy -= fy * dy / dist;
                planets[j].vx += fx * dx / dist;
                planets[j].vy += fy * dy / dist;
            }
        }
    }
}

void move(struct planet *planets) {
    int i;
    for (i = 0; i < PLANETS; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
    }
}

void draw(struct planet *planets) {
    int i;
    for (i = 0; i < PLANETS; i++) {
        printf("*");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    struct planet planets[PLANETS];
    init(planets);

    int i;
    for (i = 0; i < STEPS; i++) {
        calc_forces(planets, PLANETS);
        move(planets);
    }

    draw(planets);

    return 0;
}