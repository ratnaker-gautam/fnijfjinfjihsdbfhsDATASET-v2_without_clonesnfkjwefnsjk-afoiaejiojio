//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 101
#define V_IN 1.0
#define I_SRC 0.5
#define R 1.0
#define L 0.1
#define C 0.01
#define V_0 0.0
#define T_FIN 10.0
#define DT 0.01
#define N_STEP 1000

typedef struct {
    double v;
    double i;
} Node;

Node RLC_Circuit[3];
Node VCVS, CCCS;

void RLC_Circuit_Initialize(void) {
    for (int i = 0; i < 3; i++) {
        RLC_Circuit[i].v = V_0;
        RLC_Circuit[i].i = 0.0;
    }
    VCVS.v = 0.0;
    VCVS.i = 0.0;
    CCCS.i = I_SRC;
}

void RLC_Circuit_Step(void) {
    double L_i = (RLC_Circuit[1].i - RLC_Circuit[2].i) * L;
    double C_dv = (RLC_Circuit[2].v - RLC_Circuit[1].v) / C;
    double V_out = R * (RLC_Circuit[1].i + C_dv + I_SRC);
    double I_L = (V_IN - V_out) / R;
    double I_C = C_dv / C;

    RLC_Circuit[0].i += DT * (I_L + I_C + VCVS.i);
    RLC_Circuit[0].v += DT * (V_out + I_L * R);

    RLC_Circuit[1].i += DT * (I_L - I_C);
    RLC_Circuit[1].v += DT * (V_out + I_L * R + L_i);

    RLC_Circuit[2].i += DT * (I_C + I_L);
    RLC_Circuit[2].v += DT * (V_out + I_L * R + L_i + VCVS.v);

    VCVS.v += DT * (I_SRC * R);
}

int main(void) {
    int step_count = 0;
    double time = 0.0;

    RLC_Circuit_Initialize();

    printf("Time\tV1\tV2\tV3\tI1\tI2\tI3\tI_CCCS\n");

    while (time <= T_FIN && step_count < N_STEP) {
        RLC_Circuit_Step();
        time += DT;
        step_count++;

        printf("%f\t%f\t%f\t%f\t%f\t%f\t%f\t%f\n", time, RLC_Circuit[0].v, RLC_Circuit[1].v, RLC_Circuit[2].v, RLC_Circuit[0].i, RLC_Circuit[1].i, RLC_Circuit[2].i, I_SRC);
    }

    return 0;
}