//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define VOLTAGE_SUPPLY 5.0
#define RESISTANCE 1000.0
#define CAPACITANCE 1.0e-6
#define TIME_STEP 1e-10
#define MAX_TIME 1e-3
#define SAMPLES_PER_SEC 1e6
#define NUM_SAMPLES (int)(MAX_TIME * SAMPLES_PER_SEC)

typedef struct Circuit {
    double v_in, v_out, i, v_cap, v_res, time;
} Circuit;

void rc_filter(Circuit *circuit) {
    double time_const = RESISTANCE * CAPACITANCE;

    circuit->v_cap += (TIME_STEP / time_const) * (circuit->v_in - circuit->v_cap);
    circuit->v_res = RESISTANCE * circuit->i;
    circuit->v_out = circuit->v_cap + circuit->v_res;
}

void print_results(const char *name, Circuit circuit) {
    double time_in_sec = circuit.time / 1e9;

    printf("%s Time: %.12f(s) Voltage In: %.12f(V) Voltage Out: %.12f(V) Voltage Capacitor: %.12f(V) Voltage Resistor: %.12f(V) Current: %.12f(A)\n",
        name, time_in_sec, circuit.v_in, circuit.v_out, circuit.v_cap, circuit.v_res, circuit.i);
}

int main() {
    srand(time(NULL));
    Circuit circuit = {0};
    int i;

    printf("RetroSim v0.1\n");
    printf("=======================\n");
    printf("Simulating a simple RC Low-pass Filter\n");
    printf("=======================\n");

    circuit.time = 0;
    circuit.v_in = (VOLTAGE_SUPPLY / 2) + rand() / (RAND_MAX / 2);

    for(i = 0; i < NUM_SAMPLES; i++) {
        rc_filter(&circuit);
        if(i % 1000 == 0) print_results("Step", circuit);
        circuit.time += TIME_STEP;
    }

    print_results("Final State", circuit);

    return EXIT_SUCCESS;
}