//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: synchronous
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

// Define a struct to represent a circuit node
struct CircuitNode {
    bool isInput;
    bool isOutput;
    double value;
};

// Define a function to add two nodes to the circuit
void addNode(struct CircuitNode* circuit, struct CircuitNode node1, struct CircuitNode node2) {
    struct CircuitNode newNode;
    newNode.isInput = node1.isInput;
    newNode.isOutput = node2.isOutput;
    newNode.value = node1.value + node2.value;
    circuit[0] = newNode;
}

// Define a function to subtract two nodes from the circuit
void subtractNode(struct CircuitNode* circuit, struct CircuitNode node1, struct CircuitNode node2) {
    struct CircuitNode newNode;
    newNode.isInput = node1.isInput;
    newNode.isOutput = node2.isOutput;
    newNode.value = node1.value - node2.value;
    circuit[1] = newNode;
}

// Define a function to multiply two nodes from the circuit
void multiplyNode(struct CircuitNode* circuit, struct CircuitNode node1, struct CircuitNode node2) {
    struct CircuitNode newNode;
    newNode.isInput = node1.isInput;
    newNode.isOutput = node2.isOutput;
    newNode.value = node1.value * node2.value;
    circuit[2] = newNode;
}

// Define a function to divide two nodes from the circuit
void divideNode(struct CircuitNode* circuit, struct CircuitNode node1, struct CircuitNode node2) {
    struct CircuitNode newNode;
    newNode.isInput = node1.isInput;
    newNode.isOutput = node2.isOutput;
    newNode.value = node1.value / node2.value;
    circuit[3] = newNode;
}

// Define a function to calculate the sum of all the nodes in the circuit
double calculateSum(struct CircuitNode* circuit, int size) {
    double sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += circuit[i].value;
    }
    return sum;
}

// Define a function to calculate the product of all the nodes in the circuit
double calculateProduct(struct CircuitNode* circuit, int size) {
    double product = 1.0;
    for (int i = 0; i < size; i++) {
        product *= circuit[i].value;
    }
    return product;
}

// Define a function to calculate the average of all the nodes in the circuit
double calculateAverage(struct CircuitNode* circuit, int size) {
    double sum = calculateSum(circuit, size);
    return sum / size;
}

// Define a function to calculate the maximum value of all the nodes in the circuit
double calculateMax(struct CircuitNode* circuit, int size) {
    double max = circuit[0].value;
    for (int i = 1; i < size; i++) {
        if (circuit[i].value > max) {
            max = circuit[i].value;
        }
    }
    return max;
}

// Define a function to calculate the minimum value of all the nodes in the circuit
double calculateMin(struct CircuitNode* circuit, int size) {
    double min = circuit[0].value;
    for (int i = 1; i < size; i++) {
        if (circuit[i].value < min) {
            min = circuit[i].value;
        }
    }
    return min;
}

int main() {
    struct CircuitNode circuit[4];

    circuit[0].isInput = true;
    circuit[0].isOutput = false;
    circuit[0].value = 2.0;

    circuit[1].isInput = true;
    circuit[1].isOutput = false;
    circuit[1].value = 3.0;

    circuit[2].isInput = true;
    circuit[2].isOutput = false;
    circuit[2].value = 4.0;

    circuit[3].isInput = true;
    circuit[3].isOutput = false;
    circuit[3].value = 5.0;

    addNode(circuit, circuit[0], circuit[1]);
    subtractNode(circuit, circuit[0], circuit[2]);
    multiplyNode(circuit, circuit[1], circuit[2]);
    divideNode(circuit, circuit[0], circuit[3]);

    printf("Sum: %f\n", calculateSum(circuit, 4));
    printf("Product: %f\n", calculateProduct(circuit, 4));
    printf("Average: %f\n", calculateAverage(circuit, 4));
    printf("Maximum: %f\n", calculateMax(circuit, 4));
    printf("Minimum: %f\n", calculateMin(circuit, 4));

    return 0;
}