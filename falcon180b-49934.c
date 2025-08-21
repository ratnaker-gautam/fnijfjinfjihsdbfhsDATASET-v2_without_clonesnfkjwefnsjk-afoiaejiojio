//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define G 6.674e-11
#define DAY 86400
#define YEAR 31536000

struct planet {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
};

void advance(struct planet *p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->vz += p->az * dt;

    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

void gravity(struct planet *p, struct planet *q, double dt) {
    double dx = p->x - q->x;
    double dy = p->y - q->y;
    double dz = p->z - q->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    double force = G * p->mass * q->mass / (r * r);

    p->ax -= force * dx / r;
    p->ay -= force * dy / r;
    p->az -= force * dz / r;

    q->ax += force * dx / r;
    q->ay += force * dy / r;
    q->az += force * dz / r;
}

int main() {
    srand(time(NULL));

    struct planet sun = {0, 0, 0, 0, 0, 0, 1};
    struct planet earth = {1, 0, 0, 0, 0, 0, 0.000003};
    struct planet moon = {0.05, 0.05, 0.05, 0, 0, 0, 0.0000001};

    double dt = DAY / 1000;

    while (1) {
        advance(&earth, dt);
        advance(&moon, dt);

        gravity(&earth, &sun, dt);
        gravity(&moon, &earth, dt);
        gravity(&earth, &moon, dt);

        printf("Earth: (%f, %f, %f)\n", earth.x, earth.y, earth.z);
        printf("Moon: (%f, %f, %f)\n", moon.x, moon.y, moon.z);

        fflush(stdout);
        usleep(100000);
    }

    return 0;
}