//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define TIME_STEP 0.001
#define RC_TIME_CONSTANT 10000
#define VIN_MAX 1
#define VIN_MIN -1
#define VOUT_MAX 1
#define VOUT_MIN -1
#define N_POINTS 1000

typedef struct {
    double state;
    double last_input;
} RCFilter;

void rc_filter_update(RCFilter* filter, double input) {
    double time_constant = RC_TIME_CONSTANT;
    double resistance = 1.0;
    double capacitance = time_constant / resistance;
    double time = filter->last_input + TIME_STEP;
    double output = filter->state;

    filter->state = output + (input - output) * (1 - exp(-time / time_constant));
    filter->last_input = time;
}

int main() {
    RCFilter filter = {0.0};
    double step_voltage = VIN_MAX;
    double time = 0.0;
    double dt = TIME_STEP;
    double voltage_points[N_POINTS];

    printf("Time\tVout\n");

    for (int i = 0; i < N_POINTS; i++) {
        rc_filter_update(&filter, step_voltage);
        voltage_points[i] = filter.state;
        printf("%.6f\t%.6f\n", time, voltage_points[i]);
        time += dt;
        if (time > 1) {
            step_voltage = -step_voltage;
            time = 0.0;
        }
    }

    return 0;
}