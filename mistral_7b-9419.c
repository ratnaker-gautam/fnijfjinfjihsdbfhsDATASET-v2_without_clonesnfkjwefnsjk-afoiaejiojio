//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define Vcc 5.0 // Voltage supply
#define R1 1000.0 // Resistance 1
#define R2 2000.0 // Resistance 2
#define C1 1e-9 // Capacitance 1
#define C2 1e-9 // Capacitance 2

typedef struct {
    double v;
    double i;
} Node;

Node nodes[3];

void calc_nodes(double t, double delta_t) {
    double v1 = nodes[0].v;
    double v2 = nodes[1].v;
    double i1, i2, iC1, iC2, curr_I;

    // Romeo and Juliet connections
    i1 = (Vcc - v1) / R1;
    nodes[0].i = i1;
    v2 = v1 + i1 * R1;
    i2 = (Vcc - v2) / R2;
    nodes[1].i = i2;

    // Capacitance charging
    iC1 = (v2 - v1) / R1 / C1;
    nodes[0].v += iC1 * delta_t;
    nodes[1].v += iC1 * delta_t;

    iC2 = (v1 - v2) / R2 / C2;
    nodes[0].v += iC2 * delta_t;
    nodes[1].v += iC2 * delta_t;

    curr_I = nodes[0].i + nodes[1].i;
    printf("Time: %.4f, Node 0 voltage: %.4f, Node 0 current: %.4f, Node 1 voltage: %.4f, Node 1 current: %.4f, Total current: %.4f\n", t, nodes[0].v, nodes[0].i, nodes[1].v, nodes[1].i, curr_I);
}

int main() {
    double T, dt, t = 0.0;

    // Initialization
    nodes[0].v = 0.0;
    nodes[1].v = 0.0;

    printf("Time\tNode 0 voltage\tNode 0 current\tNode 1 voltage\tNode 1 current\tTotal current\n");

    scanf("%lf%lf", &T, &dt);

    for (; t <= T; t += dt) {
        calc_nodes(t, dt);
    }

    return 0;
}

// End of code