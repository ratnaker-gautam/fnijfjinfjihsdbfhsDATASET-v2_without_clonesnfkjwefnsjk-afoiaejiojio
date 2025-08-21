//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define Vcc 5.0
#define R1 1.0
#define R2 2.0
#define C1 1.0e-6

typedef struct {
    double v;
    double i;
} Node;

Node nodes[3];

void voltage_source(double t, double v, int node) {
    nodes[node].v += v;
}

void resistor(double t, double i, double r, int node1, int node2) {
    double v = nodes[node1].v - nodes[node2].v;
    i = v / r;
    nodes[node1].i += i;
    nodes[node2].i -= i;
}

void capacitor(double t, double q, double c, int node) {
    q += (Vcc - nodes[node].v) * c * (1.0 / (2.0 * 3.14159265358979323846 * t));
    nodes[node].v = Vcc - q / c;
}

void simulate(double t_end, double dt) {
    double t = 0;
    while (t < t_end) {
        voltage_source(t, 5.0, 1);
        resistor(t, 0, R1, 1, 2);
        resistor(t, 0, R2, 2, 3);
        capacitor(t, 0, C1, 2);
        nodes[1].i = 0;
        nodes[2].i = 0;
        nodes[3].i = 0;
        t += dt;
        printf("t = %.6f, v1 = %.6f, v2 = %.6f, i1 = %.6f, i2 = %.6f, i3 = %.6f\n", t, nodes[1].v, nodes[2].v, nodes[1].i, nodes[2].i, nodes[3].i);
    }
}

int main() {
    simulate(1e-3, 1e-9);
    return 0;
}