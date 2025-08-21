//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GRAVITY 9.8
#define POTENTIAL_BARRIER 100.0
#define MAX_SPEED 10.0
#define MIN_SPEED 0.1
#define TUNNEL_DIAMETER 10.0

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
} Particle;

double update_position(Particle *p, double dt) {
    double ax = p->vx * cos(p->x / 10.0) + p->x * GRAVITY;
    double ay = p->vy * cos(p->y / 10.0) + p->y * GRAVITY;
    p->x += ax * dt;
    p->y += ay * dt;
    return sqrt(ax * ax + ay * ay);
}

double update_speed(Particle *p, double dt) {
    double speed = sqrt(p->vx * p->vx + p->vy * p->vy);
    if (speed < MIN_SPEED) {
        p->vx = 0;
        p->vy = 0;
    } else if (speed > MAX_SPEED) {
        p->vx = 0;
        p->vy = 0;
    } else {
        p->vx *= 0.95;
        p->vy *= 0.95;
    }
    return speed;
}

int main() {
    srand(time(NULL));
    Particle p;
    p.x = 0;
    p.y = 0;
    p.vx = 0;
    p.vy = 0;
    double dt = 0.01;
    double tunnel_diameter = TUNNEL_DIAMETER;
    double potential_barrier = POTENTIAL_BARRIER;

    while (1) {
        update_position(&p, dt);
        update_speed(&p, dt);
        if (p.x < tunnel_diameter && p.y < tunnel_diameter) {
            printf("You have successfully tunneled through the potential barrier!\n");
            break;
        }
        if (p.x > potential_barrier) {
            printf("You have failed to tunnel through the potential barrier...\n");
            break;
        }
        dt *= 2;
    }
    return 0;
}