//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: creative
// Delve into the intricate realm of digital circuits with this enthralling simulation.

#include <stdio.h>
#include <stdlib.h>

typedef enum {FALSE, TRUE} bool;

// Construct an abstract representation of a digital circuit.
struct Circuit {
    int num_gates;
    struct Gate **gates;
};

// Define the fundamental building block: a logic gate.
struct Gate {
    char type;
    int num_inputs;
    struct Wire **inputs;
    struct Wire *output;
};

// Encapsulate the essence of digital signals.
struct Wire {
    bool value;
};

// Create a new circuit, setting the stage for logic adventure.
struct Circuit *create_circuit(int num_gates) {
    struct Circuit *circuit = malloc(sizeof(struct Circuit));
    circuit->num_gates = num_gates;
    circuit->gates = malloc(num_gates * sizeof(struct Gate *));
    return circuit;
}

// Introduce a gate to the circuit, empowering its logic.
struct Gate *add_gate(struct Circuit *circuit, char type, int num_inputs) {
    struct Gate *gate = malloc(sizeof(struct Gate));
    gate->type = type;
    gate->num_inputs = num_inputs;
    gate->inputs = malloc(num_inputs * sizeof(struct Wire *));
    gate->output = malloc(sizeof(struct Wire));
    circuit->gates[circuit->num_gates++] = gate;
    return gate;
}

// Connect gates through wires, establishing the flow of logic.
void connect_gates(struct Circuit *circuit, int gate_index, int input_index, struct Wire *input) {
    circuit->gates[gate_index]->inputs[input_index] = input;
}

// Simulate the circuit, unveiling the dance of logic.
void simulate_circuit(struct Circuit *circuit) {
    for (int i = 0; i < circuit->num_gates; i++) {
        struct Gate *gate = circuit->gates[i];
        switch (gate->type) {
            case 'A': // AND gate
                gate->output->value = TRUE;
                for (int j = 0; j < gate->num_inputs; j++) {
                    if (!gate->inputs[j]->value) {
                        gate->output->value = FALSE;
                        break;
                    }
                }
                break;
            case 'O': // OR gate
                gate->output->value = FALSE;
                for (int j = 0; j < gate->num_inputs; j++) {
                    if (gate->inputs[j]->value) {
                        gate->output->value = TRUE;
                        break;
                    }
                }
                break;
            case 'N': // NOT gate
                gate->output->value = !gate->inputs[0]->value;
                break;
        }
    }
}

// Print the results of the simulation, revealing the circuit's secrets.
void print_results(struct Circuit *circuit) {
    for (int i = 0; i < circuit->num_gates; i++) {
        struct Gate *gate = circuit->gates[i];
        printf("Gate %d: %c ", i + 1, gate->type);
        for (int j = 0; j < gate->num_inputs; j++) {
            printf("%d ", gate->inputs[j]->value);
        }
        printf("-> %d\n", gate->output->value);
    }
}

// The main orchestrator, where the digital symphony unfolds.
int main() {
    // Draft the blueprint for a circuit with 3 gates.
    struct Circuit *circuit = create_circuit(3);

    // Instantiate the gates, each with a vital role to play.
    struct Gate *and_gate = add_gate(circuit, 'A', 2);
    struct Gate *or_gate = add_gate(circuit, 'O', 2);
    struct Gate *not_gate = add_gate(circuit, 'N', 1);

    // Wire the gates together, creating a network of logic.
    connect_gates(circuit, 0, 0, malloc(sizeof(struct Wire)));
    connect_gates(circuit, 0, 1, malloc(sizeof(struct Wire)));
    connect_gates(circuit, 1, 0, and_gate->output);
    connect_gates(circuit, 1, 1, or_gate->output);
    connect_gates(circuit, 2, 0, not_gate->output);

    // Set the initial input values.
    circuit->gates[0]->inputs[0]->value = TRUE;
    circuit->gates[0]->inputs[1]->value = FALSE;
    circuit->gates[1]->inputs[1]->value = TRUE;
    circuit->gates[2]->inputs[0]->value = TRUE;

    // Unleash the power of simulation, revealing the circuit's inner workings.
    simulate_circuit(circuit);

    // Unveil the fruits of the simulation, displaying the gate outputs.
    print_results(circuit);

    return 0;
}