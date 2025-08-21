//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define FRAME_RATE 60

typedef struct {
    double x, y;
    double vx, vy;
    double mass;
    double radius;
} Body;

Body bodies[] = {
    {0, 0, 0, 0, 1, 10},
    {100, 100, 1, 1, 1, 10},
    {200, 200, 0, 1, 1, 10},
    {300, 300, 1, 0, 1, 10},
    {400, 400, 0, 1, 1, 10},
};

const double G = 6.674e-11;

void update(double dt) {
    for (int i = 0; i < sizeof(bodies) / sizeof(Body); i++) {
        Body *body = &bodies[i];
        for (int j = i + 1; j < sizeof(bodies) / sizeof(Body); j++) {
            Body *other = &bodies[j];
            double dx = other->x - body->x;
            double dy = other->y - body->y;
            double r = sqrt(dx * dx + dy * dy);
            double force = G * body->mass * other->mass / (r * r);
            double ax = force * dx / r;
            double ay = force * dy / r;
            body->vx += ax * dt;
            body->vy += ay * dt;
            other->vx -= ax * dt;
            other->vy -= ay * dt;
        }
        body->x += body->vx * dt;
        body->y += body->vy * dt;
    }
}

void draw() {
    for (int i = 0; i < sizeof(bodies) / sizeof(Body); i++) {
        Body *body = &bodies[i];
        printf("(%f, %f)\n", body->x, body->y);
    }
}

int main() {
    double dt = 1.0 / FRAME_RATE;
    while (1) {
        update(dt);
        draw();
    }
    return 0;
}