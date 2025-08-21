//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define Vcc 5.0 // Supply voltage (V)
#define R1 1000.0 // Resistor value (Ohms)
#define R2 100.0 // Resistor value (Ohms)
#define C 10e-6 // Capacitor value (Farads)
#define Kp 7 // Positive feedback resistance (Ohms)
#define T 0.001 // Time step (s)
#define N 1000 // Number of time steps

typedef struct {
    double v; // Voltage (V)
    double i; // Current (A)
} Node;

Node nodes[3];

void schmitt_trigger(double v_in) {
    double v_threshold = 0.7 * Vcc;
    double v_output = 0;

    nodes[0].v = v_in;
    nodes[1].v = nodes[0].v;
    nodes[2].v = v_output;

    double i_1 = (nodes[1].v - nodes[0].v) / R1;
    nodes[0].i = i_1;

    double i_2 = (nodes[2].v - nodes[1].v) / R2;
    nodes[1].i = i_2;

    nodes[1].v += T * (i_1 / C);

    if (nodes[1].v > v_threshold) {
        nodes[2].v = Vcc;
    } else {
        nodes[2].v = v_output;
    }

    v_output = nodes[2].v;
}

int main() {
    double v_input = 0.1 * Vcc; // Input voltage (V)

    for (int i = 0; i <= N; i++) {
        printf("\nTime step %d:\n", i);
        schmitt_trigger(v_input);

        printf("Node 0 voltage: %.4f V, current: %.4f A\n", nodes[0].v, nodes[0].i);
        printf("Node 1 voltage: %.4f V, current: %.4f A\n", nodes[1].v, nodes[1].i);
        printf("Node 2 voltage: %.4f V, current: %.4f A\n", nodes[2].v, nodes[1].i);

        v_input *= -1; // Toggle input voltage
    }

    return 0;
}