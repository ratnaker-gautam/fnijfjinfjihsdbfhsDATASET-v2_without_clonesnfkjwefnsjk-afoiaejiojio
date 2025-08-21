//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: minimalist
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define NAND_GATE_COUNT 16
#define INPUT_COUNT 4
#define OUTPUT_COUNT 4
#define BIT_WIDTH 1

typedef struct NandGate {
    bool input1;
    bool input2;
    bool output;
} NandGate;

void nand_gate(NandGate *gate, bool input1, bool input2) {
    gate->output = !input1 || !input2;
}

void update_output(NandGate gates[NAND_GATE_COUNT], bool inputs[INPUT_COUNT]) {
    int i;
    for (i = 0; i < NAND_GATE_COUNT; ++i) {
        if (i < INPUT_COUNT) {
            gates[i].input1 = inputs[i];
            gates[i].input2 = false;
            nand_gate(&gates[i], gates[i].input1, gates[i].input2);
        } else {
            gates[i].input1 = gates[i - 1].output;
            gates[i].input2 = gates[i - 1].output;
            nand_gate(&gates[i], gates[i].input1, gates[i].input2);
        }
    }
}

void print_output(NandGate outputs[OUTPUT_COUNT]) {
    int i;
    for (i = 0; i < OUTPUT_COUNT; ++i) {
        printf("Output %d: %d\n", i, outputs[i].output);
    }
}

int main() {
    NandGate gates[NAND_GATE_COUNT];
    bool inputs[INPUT_COUNT] = { 1, 0, 1, 0 };

    int i;
    for (i = 0; i < OUTPUT_COUNT; ++i) {
        gates[i] = (i >= INPUT_COUNT) ? (NandGate){ .output = false } : (NandGate){};
    }

    for (int counter_bit = BIT_WIDTH * (INPUT_COUNT - 1); counter_bit <= BIT_WIDTH * INPUT_COUNT; ++counter_bit) {
        update_output(gates, inputs);
        print_output(gates + INPUT_COUNT);
        for (int j = 0; j < INPUT_COUNT; ++j) {
            inputs[j] = !inputs[j];
        }
        if (counter_bit == BIT_WIDTH * INPUT_COUNT) {
            for (int j = 0; j < INPUT_COUNT; ++j) {
                inputs[j] = !inputs[j];
            }
        }
    }

    return 0;
}