//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
// Ephemeral Planet Gravity Simulation
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Planet {
    double mass;
    double x, y;
    double vx, vy;
} Planet;

double G = 6.674e-11;  // Gravitational constant

void update(Planet p[], int n, double dt) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double r2 = dx * dx + dy * dy;
            if (r2 > 0) {
                double r = sqrt(r2);
                double f = G * p[i].mass * p[j].mass / r2;
                p[i].vx += f * dx / r * dt;
                p[i].vy += f * dy / r * dt;
                p[j].vx -= f * dx / r * dt;
                p[j].vy -= f * dy / r * dt;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        p[i].x += p[i].vx * dt;
        p[i].y += p[i].vy * dt;
    }
}

void draw(Planet p[], int n, double w, double h) {
    for (int i = 0; i < n; i++) {
        double rx = (p[i].x + w / 2) / w;
        double ry = (-p[i].y + h / 2) / h;
        printf("\x1b[%d;%dH\x1b[31m*\x1b[0m", (int)round(ry * h), (int)round(rx * w));
    }
    fflush(stdout);
}

int main() {
    double w = 80, h = 25;
    int n = 5;
    Planet p[] = {
        {1e30, 0, 0, 0, 0},
        {1e24, -w/2, 0, 0, 0},
        {1e24, w/2, 0, 0, 0},
        {1e24, 0, -h/2, 0, 0},
        {1e24, 0, h/2, 0, 0},
    };
    double dt = 1e-3;
    while (1) {
        update(p, n, dt);
        draw(p, n, w, h);
        usleep(10000);
    }
    return 0;
}