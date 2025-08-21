//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.674e-11

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double m;
    Vector v, a;
} Particle;

void init_particle(Particle *p, double x, double y, double z, double m) {
    p->m = m;
    p->v.x = p->v.y = p->v.z = 0.0;
    p->a.x = p->a.y = p->a.z = 0.0;
    p->v.x = x;
    p->v.y = y;
    p->v.z = z;
}

void force_gravity(Particle *p1, Particle *p2) {
    double d = sqrt(pow(p2->v.x - p1->v.x, 2) + pow(p2->v.y - p1->v.y, 2) + pow(p2->v.z - p1->v.z, 2));
    double f = G * p1->m * p2->m / pow(d, 2);
    p1->a.x -= f * (p2->v.x - p1->v.x) / d;
    p1->a.y -= f * (p2->v.y - p1->v.y) / d;
    p1->a.z -= f * (p2->v.z - p1->v.z) / d;
}

void update_particle(Particle *p, double dt) {
    p->v.x += p->a.x * dt;
    p->v.y += p->a.y * dt;
    p->v.z += p->a.z * dt;
    p->a.x = 0.0;
    p->a.y = 0.0;
    p->a.z = 0.0;
}

void print_particle(Particle *p) {
    printf("Particle %p\n", p);
    printf("m = %f\n", p->m);
    printf("v = (%f, %f, %f)\n", p->v.x, p->v.y, p->v.z);
    printf("a = (%f, %f, %f)\n", p->a.x, p->a.y, p->a.z);
}

int main() {
    Particle p1, p2;
    init_particle(&p1, 0.0, 0.0, 0.0, 1.0);
    init_particle(&p2, 1.0, 0.0, 0.0, 1.0);
    for (int i = 0; i < 10000; i++) {
        force_gravity(&p1, &p2);
        update_particle(&p1, 0.001);
        update_particle(&p2, 0.001);
        print_particle(&p1);
        print_particle(&p2);
    }
    return 0;
}