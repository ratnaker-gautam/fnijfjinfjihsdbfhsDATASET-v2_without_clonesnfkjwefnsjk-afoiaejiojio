//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double r;
    double c;
} RC;

typedef struct {
    double r;
    double l;
    double c;
} RLC;

typedef struct {
    double v;
    double i;
} Node;

void solve_rc(RC *rc, double v0, double t) {
    double r = rc->r;
    double c = rc->c;
    double t_final = t / (r * c);
    double t_step = t_final / 1000;
    double v = v0;

    for (int i = 0; i <= t_final; i += t_step) {
        printf("%f %f\n", i * t_step, v);
        v = v * exp(-i * t_step / (r * c));
    }
}

void solve_rlc(RLC *rlc, double v0, double t) {
    double r = rlc->r;
    double l = rlc->l;
    double c = rlc->c;
    double t_final = t / (2 * PI * sqrt(l * c));
    double t_step = t_final / 1000;
    double v = v0;

    for (int i = 0; i <= t_final; i += t_step) {
        printf("%f %f\n", i * t_step, v);
        v = v * cos(i * t_step * sqrt(l * c));
    }
}

int main() {
    RC rc = {.r = 1000,.c = 1e-6 };
    RLC rlc = {.r = 1000,.l = 1e-3,.c = 1e-6 };
    Node node = {.v = 5,.i = 0 };

    solve_rc(&rc, 5, 1);
    solve_rlc(&rlc, 5, 1);

    return 0;
}