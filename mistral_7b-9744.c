//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <time.h>

#define VDD 1.0
#define VSS -1.0
#define INPUT1_VOLTAGE 0.5
#define INPUT2_VOLTAGE 0.5
#define TIME_STEP 1e-12
#define TIME_MAX 1e-6
#define C1 1e-12
#define R1 1e6
#define R2 1e6

typedef struct {
    double v;
    double i;
} Node;

typedef struct {
    char name[10];
    double w;
    int type;
} Component;

typedef struct {
    Node input1, input2, output;
    Component nand;
} NAND;

void nand_model(NAND *nd) {
    double v1 = nd->input1.v;
    double v2 = nd->input2.v;

    nd->nand.w = VDD + tanh((VDD - v1) / (2 * 1.414)) * (VDD - INPUT1_VOLTAGE) +
                 tanh((VDD - v2) / (2 * 1.414)) * (VDD - INPUT2_VOLTAGE) +
                 log(2) / 2;

    nd->output.v = nd->nand.w;
}

void simulate_step(NAND *nd) {
    double C_charge = (nd->input1.v - nd->output.v) * TIME_STEP * C1;
    double I_input = C_charge / (R1 + R2);

    nd->input1.v += I_input * TIME_STEP;

    nand_model(nd);

    double C_discharge = (nd->output.v - nd->input2.v) * TIME_STEP * C1;
    double I_output = C_discharge / (R1 + R2);

    nd->output.i += I_output;
    nd->input2.v += I_output * TIME_STEP;
}

void simulate(NAND *nd) {
    clock_t start = clock();

    while (nd->output.v < TIME_MAX) {
        simulate_step(nd);
    }

    clock_t end = clock();
    double time_elapsed = (end - start) * 1e-3;

    printf("Simulation time: %.6f ms\n", time_elapsed);
    printf("Output voltage: %.6f V\n", nd->output.v);
}

int main() {
    NAND nd = {
        {.v = VSS, .i = 0},
        {.v = INPUT1_VOLTAGE, .i = 0},
        {.v = INPUT2_VOLTAGE, .i = 0},
        {"NAND", 0, 2},
    };

    strcpy(nd.nand.name, "NAND");

    simulate(&nd);

    return 0;
}