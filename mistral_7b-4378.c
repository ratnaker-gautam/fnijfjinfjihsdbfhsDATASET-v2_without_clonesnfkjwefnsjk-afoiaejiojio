//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: complete
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <complex.h>

#define PI M_PI

typedef struct {
    double v;
    double i;
} Node;

typedef struct {
    char name[20];
    double r;
    double c;
} Component;

void rc_low_pass_filter(Node input, Node output, Component rc) {
    Node temp;
    double time = 0.0;
    double dt = 0.00001;
    double v_input = input.v;
    double i_output = output.i;
    double i_temp = 0.0;

    printf("Time\tV(in)\tI(out)\n");

    temp.v = v_input;
    temp.i = 0.0;

    for (int i = 0; i < 100000; i++) {
        time += dt;

        i_temp = (v_input - output.v) / rc.r;

        output.v += dt * (i_temp + output.i / (2 * PI * rc.c));
        output.i += dt * (i_temp - output.i);

        input.v += dt * i_temp;
        input.i += dt * (v_input / rc.r - i_temp);

        printf("%.6f\t%.6f\t%.6f\n", time, input.v, output.i);

        v_input = input.v;
        i_output = output.i;
    }
}

int main() {
    Node input = {0.0, 0.0};
    Node output = {0.0, 0.0};
    Component rc = {"R-C Filter", 1000.0, 1.0};

    rc_low_pass_filter(input, output, rc);

    return 0;
}