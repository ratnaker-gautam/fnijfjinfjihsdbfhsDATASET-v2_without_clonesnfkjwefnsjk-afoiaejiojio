//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Dennis Ritchie
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define VIN 1.0
#define R 1000.0
#define C 1.0e-6
#define TIME_STEP 1e-9
#define TIME_MAX 1e-3
#define N_STEPS (int)(TIME_MAX / TIME_STEP)

typedef struct {
    double v;
    double i;
} CircuitElement;

CircuitElement rc_filter(CircuitElement element, double input) {
    double r_component = element.v / R;
    double i_new = (input - element.v) / R + C * element.i;

    element.v += TIME_STEP * (r_component + i_new);
    element.i = i_new;

    return element;
}

CircuitElement init_element() {
    CircuitElement element = {0};
    element.v = 0;
    return element;
}

void print_state(CircuitElement element) {
    printf("Voltage: %.6f\n", element.v);
    printf("Current: %.6f\n", element.i);
}

int main() {
    CircuitElement rc = init_element();
    double input;
    int i;

    printf("R-C Low-Pass Filter Simulation\n");
    printf("--------------------------------\n");

    for (i = 0; i <= N_STEPS; i++) {
        if (i > 0) {
            input = VIN;
            rc = rc_filter(rc, input);
            printf("\n");
            print_state(rc);
        }
    }

    return 0;
}