//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Define the complex number type
typedef double complex Complex;

// Define the circuit element types
typedef enum {
  RESISTOR,
  CAPACITOR,
  INDUCTOR,
  VOLTAGE_SOURCE,
  CURRENT_SOURCE
} CircuitElementType;

// Define the circuit element structures
typedef struct {
  CircuitElementType type;
  double value;
} CircuitElement;

// Define the circuit structure
typedef struct {
  int numElements;
  CircuitElement* elements;
} Circuit;

// Function to create a new circuit
Circuit* circuit_new(int numElements) {
  Circuit* circuit = malloc(sizeof(Circuit));
  circuit->numElements = numElements;
  circuit->elements = malloc(numElements * sizeof(CircuitElement));
  return circuit;
}

// Function to add an element to a circuit
void circuit_add_element(Circuit* circuit, CircuitElement element) {
  circuit->elements[circuit->numElements++] = element;
}

// Function to print a circuit
void circuit_print(Circuit* circuit) {
  for (int i = 0; i < circuit->numElements; i++) {
    CircuitElement element = circuit->elements[i];
    switch (element.type) {
      case RESISTOR:
        printf("Resistor: %f ohms\n", element.value);
        break;
      case CAPACITOR:
        printf("Capacitor: %f farads\n", element.value);
        break;
      case INDUCTOR:
        printf("Inductor: %f henrys\n", element.value);
        break;
      case VOLTAGE_SOURCE:
        printf("Voltage source: %f volts\n", element.value);
        break;
      case CURRENT_SOURCE:
        printf("Current source: %f amps\n", element.value);
        break;
    }
  }
}

// Function to simulate a circuit
void circuit_simulate(Circuit* circuit) {
  // Create a matrix to store the circuit equations
  Complex** matrix = malloc(circuit->numElements * sizeof(Complex*));
  for (int i = 0; i < circuit->numElements; i++) {
    matrix[i] = malloc(circuit->numElements * sizeof(Complex));
  }

  // Initialize the matrix to zero
  for (int i = 0; i < circuit->numElements; i++) {
    for (int j = 0; j < circuit->numElements; j++) {
      matrix[i][j] = 0;
    }
  }

  // Populate the matrix with the circuit equations
  for (int i = 0; i < circuit->numElements; i++) {
    CircuitElement element1 = circuit->elements[i];
    for (int j = 0; j < circuit->numElements; j++) {
      CircuitElement element2 = circuit->elements[j];
      switch (element1.type) {
        case RESISTOR:
          if (i == j) {
            matrix[i][j] = element1.value;
          }
          break;
        case CAPACITOR:
          if (i == j) {
            matrix[i][j] = 1 / element1.value;
          }
          break;
        case INDUCTOR:
          if (i == j) {
            matrix[i][j] = element1.value;
          }
          break;
        case VOLTAGE_SOURCE:
          if (i == j) {
            matrix[i][j] = 1;
          } else if (j == circuit->numElements - 1) {
            matrix[i][j] = -1;
          }
          break;
        case CURRENT_SOURCE:
          if (i == circuit->numElements - 1) {
            matrix[i][j] = 1;
          } else if (j == circuit->numElements - 1) {
            matrix[i][j] = -1;
          }
          break;
      }
    }
  }

  // Solve the matrix using Gaussian elimination
  for (int i = 0; i < circuit->numElements; i++) {
    // Normalize the ith row
    Complex pivot = matrix[i][i];
    for (int j = 0; j < circuit->numElements; j++) {
      matrix[i][j] /= pivot;
    }

    // Subtract the ith row from all other rows
    for (int j = 0; j < circuit->numElements; j++) {
      if (j != i) {
        Complex factor = matrix[j][i];
        for (int k = 0; k < circuit->numElements; k++) {
          matrix[j][k] -= factor * matrix[i][k];
        }
      }
    }
  }

  // Extract the solution from the matrix
  Complex* solution = malloc(circuit->numElements * sizeof(Complex));
  for (int i = 0; i < circuit->numElements; i++) {
    solution[i] = matrix[i][circuit->numElements - 1];
  }

  // Print the solution
  for (int i = 0; i < circuit->numElements; i++) {
    printf("Node %d: %f volts\n", i, creal(solution[i]));
  }

  // Free the memory allocated for the matrix and the solution
  for (int i = 0; i < circuit->numElements; i++) {
    free(matrix[i]);
  }
  free(matrix);
  free(solution);
}

// Main function
int main() {
  // Create a new circuit
  Circuit* circuit = circuit_new(5);

  // Add elements to the circuit
  circuit_add_element(circuit, (CircuitElement) {RESISTOR, 10});
  circuit_add_element(circuit, (CircuitElement) {CAPACITOR, 1e-6});
  circuit_add_element(circuit, (CircuitElement) {INDUCTOR, 1e-3});
  circuit_add_element(circuit, (CircuitElement) {VOLTAGE_SOURCE, 10});
  circuit_add_element(circuit, (CircuitElement) {CURRENT_SOURCE, 1});

  // Print the circuit
  circuit_print(circuit);

  // Simulate the circuit
  circuit_simulate(circuit);

  // Free the memory allocated for the circuit
  free(circuit);

  return 0;
}