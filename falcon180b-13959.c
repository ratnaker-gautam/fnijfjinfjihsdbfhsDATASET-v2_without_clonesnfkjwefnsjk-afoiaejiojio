//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double R;
    double C;
    double V;
} Circuit;

void initCircuit(Circuit* c) {
    c->R = 1000;
    c->C = 1e-6;
    c->V = 0;
}

double calculate(Circuit* c) {
    double V = c->V;
    double R = c->R;
    double C = c->C;

    double I = (V - V / R) / C;

    double dV = I / C;

    V += dV;

    if (V < 0) {
        V = 0;
    }

    return V;
}

int main() {
    srand(time(NULL));

    Circuit c;
    initCircuit(&c);

    for (int i = 0; i < 100000; i++) {
        double V = calculate(&c);
        printf("%f\n", V);
    }

    return 0;
}