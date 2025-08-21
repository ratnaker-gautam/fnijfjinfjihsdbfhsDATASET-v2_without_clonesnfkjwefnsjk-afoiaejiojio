//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double m;
    char *name;
} Body;

void initBody(Body *b, double x, double y, double vx, double vy, double m, char *name) {
    b->x = x;
    b->y = y;
    b->vx = vx;
    b->vy = vy;
    b->m = m;
    b->name = name;
}

void updateBody(Body *b, double dt) {
    b->x += b->vx * dt;
    b->y += b->vy * dt;
}

double distance(Body *b1, Body *b2) {
    return sqrt((b1->x - b2->x) * (b1->x - b2->x) + (b1->y - b2->y) * (b1->y - b2->y));
}

int main() {
    // Romeo and Juliet
    Body romeo, juliet;
    initBody(&romeo, 0, 0, 1, 0, 1, "Romeo");
    initBody(&juliet, 10, 0, -1, 0, 1, "Juliet");

    // Simulation parameters
    double dt = 0.01;
    double t = 0;

    // Simulation loop
    while (t < 10) {
        // Update positions
        updateBody(&romeo, dt);
        updateBody(&juliet, dt);

        // Check for collision
        if (distance(&romeo, &juliet) < 0.1) {
            printf("Romeo and Juliet have collided!\n");
            break;
        }

        // Update time
        t += dt;
    }

    return 0;
}