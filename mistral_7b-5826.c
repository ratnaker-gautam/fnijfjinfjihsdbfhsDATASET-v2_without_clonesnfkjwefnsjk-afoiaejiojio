//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define RESISTOR 1000.0
#define CAPACITOR 1.0e-3
#define TIME_CONSTANT RESISTOR * CAPACITOR
#define CUTOFF_FREQUENCY 159.2
#define SAMPLE_FREQUENCY 10000.0
#define TIME_STEP SAMPLE_FREQUENCY / 1000.0
#define PI M_PI

typedef struct {
    double voltage;
    double charge;
} Node;

void r_c_low_pass_filter(Node *input, Node *output, double time_step) {
    double time_constant = TIME_CONSTANT;
    double capacitance = CAPACITOR;
    double resistance = RESISTOR;
    double input_voltage = input->voltage;
    double output_voltage = output->voltage;
    double charge_change = (input_voltage - output_voltage) * time_step / time_constant;

    output->voltage += charge_change;
    input->charge += (input_voltage - output_voltage) * time_step * capacitance;
}

void print_nodes(Node *input, Node *output) {
    printf("Input voltage: %.4f V\n", input->voltage);
    printf("Input charge: %.4f C\n", input->charge);
    printf("Output voltage: %.4f V\n", output->voltage);
}

int main() {
    srand(time(NULL));
    Node input = {0.0, 0.0};
    Node output = {0.0, 0.0};
    double time = 0.0;
    int num_steps = SAMPLE_FREQUENCY / TIME_STEP;

    for (int i = 0; i < num_steps; i++) {
        r_c_low_pass_filter(&input, &output, TIME_STEP);
        if (i % 100 == 0) {
            printf("Step %d:\n", i);
            print_nodes(&input, &output);
            printf("\n");
        }
        time += TIME_STEP;
    }

    return 0;
}