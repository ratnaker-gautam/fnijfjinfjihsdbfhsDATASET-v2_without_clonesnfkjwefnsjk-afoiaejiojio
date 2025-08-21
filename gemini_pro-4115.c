//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define M_PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double m;
} Body;

Body bodies[100];
int numBodies = 0;

void addBody(double x, double y, double vx, double vy, double m) {
    bodies[numBodies].x = x;
    bodies[numBodies].y = y;
    bodies[numBodies].vx = vx;
    bodies[numBodies].vy = vy;
    bodies[numBodies].m = m;
    numBodies++;
}

void update(double dt) {
    for (int i = 0; i < numBodies; i++) {
        for (int j = i + 1; j < numBodies; j++) {
            double dx = bodies[i].x - bodies[j].x;
            double dy = bodies[i].y - bodies[j].y;
            double distSq = dx * dx + dy * dy;
            if (distSq < 0.0001) {
                continue;
            }
            double invDist = 1.0 / sqrt(distSq);
            double force = 1.0 / distSq;
            bodies[i].vx += force * dx * bodies[j].m * invDist;
            bodies[i].vy += force * dy * bodies[j].m * invDist;
            bodies[j].vx -= force * dx * bodies[i].m * invDist;
            bodies[j].vy -= force * dy * bodies[i].m * invDist;
        }
    }
    for (int i = 0; i < numBodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }
}

void draw() {
    for (int i = 0; i < numBodies; i++) {
        printf("Body %d: (%.2f, %.2f)\n", i, bodies[i].x, bodies[i].y);
    }
}

int main() {
    addBody(0.0, 0.0, 0.0, 0.0, 1.0);
    addBody(1.0, 0.0, 0.0, 0.0, 1.0);
    addBody(0.0, 1.0, 0.0, 0.0, 1.0);
    addBody(1.0, 1.0, 0.0, 0.0, 1.0);
    addBody(0.5, 0.5, 0.0, 0.0, 1.0);

    for (int i = 0; i < 1000; i++) {
        update(0.01);
    }

    draw();

    return 0;
}