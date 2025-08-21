//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI M_PI

typedef struct {
    double x;
    double v;
    double a;
} Particle;

const double k = 100.0; // spring constant
const double m = 0.1; // mass
const double damping = 0.1; // damping coefficient
const double initial_displacement = 1.0;
const double time_step = 0.01;
const double time_limit = 10.0;

void calculate_forces(Particle *p) {
    p->a = -k * (p->x - initial_displacement) / m - damping * p->v;
}

void update(Particle *p) {
    double old_x = p->x;
    double old_v = p->v;

    p->v += p->a * time_step;
    p->x += p->v * time_step;

    calculate_forces(p);
}

int main() {
    Particle p = {.x = initial_displacement, .v = 0.0};
    double time = 0.0;

    printf("Time\tPosition\tVelocity\n");

    while (time < time_limit && fabs(p.x - initial_displacement) > 0.01) {
        calculate_forces(&p);
        update(&p);

        printf("%.4f\t%.4f\t%.4f\n", time, p.x, p.v);
        time += time_step;
    }

    printf("Finished simulation.\n");

    return 0;
}