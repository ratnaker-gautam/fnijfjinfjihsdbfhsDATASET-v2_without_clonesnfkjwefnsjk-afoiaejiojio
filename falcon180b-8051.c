//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    double x, y, theta;
    double v, w;
} Vehicle;

void move(Vehicle *v, double dt) {
    v->x += v->v * cos(v->theta) * dt;
    v->y += v->v * sin(v->theta) * dt;
    v->theta += v->w * dt;
}

void turn(Vehicle *v, double dtheta) {
    v->w = dtheta;
}

void update(Vehicle *v, Point *p, double dt) {
    double dx = p->x - v->x;
    double dy = p->y - v->y;
    double dist = sqrt(dx * dx + dy * dy);
    double desired_theta = atan2(dy, dx);
    double dtheta = desired_theta - v->theta;
    double turn_rate = 0.5 * dtheta;
    turn(v, turn_rate * dt);
    move(v, dt);
}

int main() {
    int n = 10;
    Vehicle v[n];
    Point p[n];
    for (int i = 0; i < n; i++) {
        v[i].x = rand() % 100;
        v[i].y = rand() % 100;
        v[i].theta = rand() % 360;
        v[i].v = 0.1;
        v[i].w = 0.0;
    }
    for (int i = 0; i < n; i++) {
        p[i].x = rand() % 100;
        p[i].y = rand() % 100;
    }
    while (1) {
        for (int i = 0; i < n; i++) {
            update(&v[i], &p[i], 0.1);
        }
    }
    return 0;
}