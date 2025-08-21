//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

/* Macro definitions */
#define PI M_PI
#define VIN 1.0
#define R 1.0e3
#define C 1.0e-6
#define TIME_STEP 1.0e-9
#define MAX_TIME 1.0e-3
#define STEPS (MAX_TIME / TIME_STEP)

typedef struct { double v, i; } node_t;

void rc_lowpass(double *vout, double rc_time_constant, double input) {
    double time_constant = rc_time_constant;
    double resistance = 1.0 / time_constant;
    double capacitance = time_constant;
    double input_voltage = input;
    double output_voltage = *vout;
    double time = 0.0;
    double vc = 0.0;
    double ix = 0.0;

    for (int i = 0; i < STEPS; i++) {
        time += TIME_STEP;
        vc = output_voltage + (input_voltage - output_voltage) * (TIME_STEP / time_constant);
        ix = (input_voltage - vc) / resistance;
        output_voltage += ix * TIME_STEP;
        *vout = output_voltage;
    }
}

int main() {
    node_t nodes[2];
    double vout = 0.0;

    /* Initialize nodes */
    nodes[0].v = 0.0;
    nodes[0].i = 0.0;
    nodes[1].v = 0.0;
    nodes[1].i = 0.0;

    /* Run RC low-pass filter simulation */
    rc_lowpass(&vout, C * R, VIN);

    /* Print output voltage at each time step */
    printf("Time\tOutput Voltage\n");
    for (int i = 0; i < STEPS; i++) {
        printf("%e\t%e\n", i * TIME_STEP, vout);
    }

    return 0;
}