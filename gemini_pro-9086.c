//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

typedef struct {
    bool value;
} Wire;

typedef struct {
    Wire *input1;
    Wire *input2;
    Wire *output;
} AndGate;

typedef struct {
    Wire *input;
    Wire *output;
} NotGate;

void initWire(Wire *wire, bool value) {
    wire->value = value;
}

void initAndGate(AndGate *gate, Wire *input1, Wire *input2, Wire *output) {
    gate->input1 = input1;
    gate->input2 = input2;
    gate->output = output;
}

void initNotGate(NotGate *gate, Wire *input, Wire *output) {
    gate->input = input;
    gate->output = output;
}

void updateAndGate(AndGate *gate) {
    gate->output->value = gate->input1->value && gate->input2->value;
}

void updateNotGate(NotGate *gate) {
    gate->output->value = !gate->input->value;
}

int main() {
    // Create wires
    Wire w1, w2, w3, w4;

    // Create gates
    AndGate and1, and2;
    NotGate not1;

    // Initialize wires
    initWire(&w1, true);
    initWire(&w2, true);
    initWire(&w3, false);
    initWire(&w4, false);

    // Initialize gates
    initAndGate(&and1, &w1, &w2, &w3);
    initAndGate(&and2, &w1, &w4, &w4);
    initNotGate(&not1, &w3, &w4);

    // Update gates
    updateAndGate(&and1);
    updateAndGate(&and2);
    updateNotGate(&not1);

    // Print wire values
    printf("w1: %d\n", w1.value);
    printf("w2: %d\n", w2.value);
    printf("w3: %d\n", w3.value);
    printf("w4: %d\n", w4.value);

    return 0;
}