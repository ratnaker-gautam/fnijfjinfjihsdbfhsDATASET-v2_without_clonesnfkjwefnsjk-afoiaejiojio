//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100
#define MAX_INPUTS 10
#define MAX_OUTPUTS 10

typedef struct {
    int num_inputs;
    int num_outputs;
    int inputs[MAX_INPUTS];
    int outputs[MAX_OUTPUTS];
    int logic_function;  // 0 for AND, 1 for OR, 2 for XOR
} gate_t;

typedef struct {
    int num_gates;
    gate_t gates[MAX_NODES];
} circuit_t;

circuit_t circuit;

void init_circuit() {
    circuit.num_gates = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        circuit.gates[i].num_inputs = 0;
        circuit.gates[i].num_outputs = 0;
        for (int j = 0; j < MAX_INPUTS; j++) {
            circuit.gates[i].inputs[j] = -1;
        }
        for (int j = 0; j < MAX_OUTPUTS; j++) {
            circuit.gates[i].outputs[j] = -1;
        }
        circuit.gates[i].logic_function = -1;
    }
}

void add_gate(int num_inputs, int num_outputs, int logic_function) {
    if (circuit.num_gates == MAX_NODES) {
        fprintf(stderr, "Error: too many gates\n");
        exit(EXIT_FAILURE);
    }

    gate_t *gate = &circuit.gates[circuit.num_gates++];

    gate->num_inputs = num_inputs;
    gate->num_outputs = num_outputs;
    gate->logic_function = logic_function;
}

void add_connection(int gate_index, int output_index, int input_index) {
    if (circuit.gates[gate_index].outputs[output_index] != -1) {
        fprintf(stderr, "Error: output already connected\n");
        exit(EXIT_FAILURE);
    }

    if (circuit.gates[input_index].inputs[output_index] != -1) {
        fprintf(stderr, "Error: input already connected\n");
        exit(EXIT_FAILURE);
    }

    circuit.gates[gate_index].outputs[output_index] = input_index;
    circuit.gates[input_index].inputs[output_index] = gate_index;
}

void print_circuit() {
    for (int i = 0; i < circuit.num_gates; i++) {
        gate_t *gate = &circuit.gates[i];

        printf("Gate %d: %s (%d inputs, %d outputs)\n", i,
               gate->logic_function == 0 ? "AND" :
               gate->logic_function == 1 ? "OR" :
               gate->logic_function == 2 ? "XOR" : "UNKNOWN",
               gate->num_inputs, gate->num_outputs);

        for (int j = 0; j < gate->num_inputs; j++) {
            printf("  Input %d: ", j);
            if (gate->inputs[j] == -1) {
                printf("none\n");
            } else {
                printf("gate %d, output %d\n", gate->inputs[j], j);
            }
        }

        for (int j = 0; j < gate->num_outputs; j++) {
            printf("  Output %d: ", j);
            if (gate->outputs[j] == -1) {
                printf("none\n");
            } else {
                printf("gate %d, input %d\n", gate->outputs[j], j);
            }
        }
    }
}

void simulate_circuit() {
    // Initialize gate outputs to unknown
    for (int i = 0; i < circuit.num_gates; i++) {
        for (int j = 0; j < circuit.gates[i].num_outputs; j++) {
            circuit.gates[i].outputs[j] = -1;
        }
    }

    // Propagate values through the circuit
    int changed;
    do {
        changed = 0;
        for (int i = 0; i < circuit.num_gates; i++) {
            gate_t *gate = &circuit.gates[i];

            // Compute gate output(s)
            int output = -1;
            switch (gate->logic_function) {
            case 0:  // AND
                output = 1;
                for (int j = 0; j < gate->num_inputs; j++) {
                    int input = circuit.gates[gate->inputs[j]].outputs[j];
                    if (input == 0) {
                        output = 0;
                        break;
                    }
                }
                break;
            case 1:  // OR
                output = 0;
                for (int j = 0; j < gate->num_inputs; j++) {
                    int input = circuit.gates[gate->inputs[j]].outputs[j];
                    if (input == 1) {
                        output = 1;
                        break;
                    }
                }
                break;
            case 2:  // XOR
                output = 0;
                for (int j = 0; j < gate->num_inputs; j++) {
                    int input = circuit.gates[gate->inputs[j]].outputs[j];
                    output ^= input;
                }
                break;
            }

            // Update gate output(s)
            for (int j = 0; j < gate->num_outputs; j++) {
                if (gate->outputs[j] != output) {
                    gate->outputs[j] = output;
                    changed = 1;
                }
            }
        }
    } while (changed);
}

int main() {
    // Initialize circuit
    init_circuit();

    // Add gates
    add_gate(2, 1, 0);  // AND gate
    add_gate(2, 1, 1);  // OR gate
    add_gate(2, 1, 2);  // XOR gate

    // Add connections
    add_connection(0, 0, 0);  // Connect input 0 of AND gate to output 0 of input gate
    add_connection(0, 0, 1);  // Connect input 1 of AND gate to output 0 of input gate
    add_connection(1, 0, 0);  // Connect input 0 of OR gate to output 0 of input gate
    add_connection(1, 0, 1);  // Connect input 1 of OR gate to output 0 of input gate
    add_connection(2, 0, 0);  // Connect input 0 of XOR gate to output 0 of input gate
    add_connection(2, 0, 1);  // Connect input 1 of XOR gate to output 0 of input gate

    // Print circuit
    print_circuit();

    // Simulate circuit
    simulate_circuit();

    // Print circuit outputs
    for (int i = 0; i < circuit.num_gates; i++) {
        gate_t *gate = &circuit.gates[i];

        for (int j = 0; j < gate->num_outputs; j++) {
            printf("Output %d of gate %d: %d\n", j, i, gate->outputs[j]);
        }
    }

    return 0;
}