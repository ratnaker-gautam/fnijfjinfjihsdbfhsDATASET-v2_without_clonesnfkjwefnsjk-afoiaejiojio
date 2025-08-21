//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define N 10
typedef struct {
    double x, y, vx, vy, mass;
} Planet;
Planet planets[N];
void init() {
    int i;
    for (i = 0; i < N; i++) {
        planets[i].x = (i % 2 == 0) ? 20 + i * 2 : 80 - i * 2;
        planets[i].y = 50;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].mass = (i % 2 == 0) ? 10 : 5;
    }
}
void update() {
    int i, j;
    double dx, dy, fx, fy;
    for (i = 0; i < N; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
        for (j = 0; j < N; j++) {
            if (i != j) {
                dx = planets[i].x - planets[j].x;
                dy = planets[i].y - planets[j].y;
                fx = dx * (planets[j].mass / pow(pow(dx, 2) + pow(dy, 2), 1.5));
                fy = dy * (planets[j].mass / pow(pow(dx, 2) + pow(dy, 2), 1.5));
                planets[i].vx += fx;
                planets[i].vy += fy;
            }
        }
    }
}
int main() {
    init();
    int iterations = 100;
    for (int i = 0; i < iterations; i++) {
        update();
        if (i % 10 == 0) {
            for (int j = 0; j < N; j++) {
                printf("(%lf, %lf) ", planets[j].x, planets[j].y);
            }
            printf("\n");
        }
    }
    return 0;
}