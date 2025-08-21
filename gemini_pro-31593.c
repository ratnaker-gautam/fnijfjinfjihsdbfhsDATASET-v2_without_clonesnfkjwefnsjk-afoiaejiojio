//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Define the complex number type
typedef double complex complex_t;

// Define the circuit element types
typedef enum {
    RESISTOR,
    CAPACITOR,
    INDUCTOR
} element_type;

// Define the circuit element struct
typedef struct {
    element_type type;
    double value;
} element;

// Define the circuit struct
typedef struct {
    int num_elements;
    element *elements;
} circuit;

// Create a new circuit
circuit *create_circuit(int num_elements) {
    circuit *c = malloc(sizeof(circuit));
    if (c == NULL) {
        return NULL;
    }

    c->num_elements = num_elements;
    c->elements = malloc(num_elements * sizeof(element));
    if (c->elements == NULL) {
        free(c);
        return NULL;
    }

    return c;
}

// Destroy a circuit
void destroy_circuit(circuit *c) {
    free(c->elements);
    free(c);
}

// Add an element to a circuit
int add_element(circuit *c, element_type type, double value) {
    if (c->num_elements == 0) {
        c->elements = malloc(sizeof(element));
        if (c->elements == NULL) {
            return -1;
        }

        c->num_elements = 1;
    } else {
        c->elements = realloc(c->elements, (c->num_elements + 1) * sizeof(element));
        if (c->elements == NULL) {
            return -1;
        }

        c->num_elements++;
    }

    element *e = &c->elements[c->num_elements - 1];
    e->type = type;
    e->value = value;

    return 0;
}

// Compute the impedance of a circuit
complex_t compute_impedance(circuit *c, double frequency) {
    complex_t impedance = 0;

    for (int i = 0; i < c->num_elements; i++) {
        element *e = &c->elements[i];

        switch (e->type) {
            case RESISTOR:
                impedance += e->value;
                break;
            case CAPACITOR:
                impedance += 1 / (I * 2 * M_PI * frequency * e->value);
                break;
            case INDUCTOR:
                impedance += I * 2 * M_PI * frequency * e->value;
                break;
        }
    }

    return impedance;
}

// Print the impedance of a circuit
void print_impedance(circuit *c, double frequency) {
    complex_t impedance = compute_impedance(c, frequency);

    printf("The impedance of the circuit at %f Hz is %f + %fi ohms\n", frequency, creal(impedance), cimag(impedance));
}

// main() function
int main() {
    // Create a circuit
    circuit *c = create_circuit(3);
    if (c == NULL) {
        return 1;
    }

    // Add elements to the circuit
    add_element(c, RESISTOR, 100);
    add_element(c, CAPACITOR, 1e-6);
    add_element(c, INDUCTOR, 1e-3);

    // Print the impedance of the circuit at different frequencies
    for (double frequency = 100; frequency <= 10000; frequency *= 10) {
        print_impedance(c, frequency);
    }

    // Destroy the circuit
    destroy_circuit(c);

    return 0;
}