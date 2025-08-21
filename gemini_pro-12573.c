//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the truth table for a 2-input AND gate
bool and_gate(bool a, bool b) {
    return a && b;
}

// Define the truth table for a 2-input OR gate
bool or_gate(bool a, bool b) {
    return a || b;
}

// Define the truth table for a 2-input XOR gate
bool xor_gate(bool a, bool b) {
    return a != b;
}

// Define the truth table for a 2-input NAND gate
bool nand_gate(bool a, bool b) {
    return !(a && b);
}

// Define the truth table for a 2-input NOR gate
bool nor_gate(bool a, bool b) {
    return !(a || b);
}

// Define the truth table for a 2-input XNOR gate
bool xnor_gate(bool a, bool b) {
    return !(a != b);
}

int main() {
    // Create a truth table for a 2-input AND gate
    printf("Truth table for a 2-input AND gate:\n");
    printf("A | B | Out\n");
    printf("---|---|---\n");
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            printf("%d | %d | %d\n", a, b, and_gate(a, b));
        }
    }

    // Create a truth table for a 2-input OR gate
    printf("\nTruth table for a 2-input OR gate:\n");
    printf("A | B | Out\n");
    printf("---|---|---\n");
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            printf("%d | %d | %d\n", a, b, or_gate(a, b));
        }
    }

    // Create a truth table for a 2-input XOR gate
    printf("\nTruth table for a 2-input XOR gate:\n");
    printf("A | B | Out\n");
    printf("---|---|---\n");
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            printf("%d | %d | %d\n", a, b, xor_gate(a, b));
        }
    }

    // Create a truth table for a 2-input NAND gate
    printf("\nTruth table for a 2-input NAND gate:\n");
    printf("A | B | Out\n");
    printf("---|---|---\n");
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            printf("%d | %d | %d\n", a, b, nand_gate(a, b));
        }
    }

    // Create a truth table for a 2-input NOR gate
    printf("\nTruth table for a 2-input NOR gate:\n");
    printf("A | B | Out\n");
    printf("---|---|---\n");
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            printf("%d | %d | %d\n", a, b, nor_gate(a, b));
        }
    }

    // Create a truth table for a 2-input XNOR gate
    printf("\nTruth table for a 2-input XNOR gate:\n");
    printf("A | B | Out\n");
    printf("---|---|---\n");
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            printf("%d | %d | %d\n", a, b, xnor_gate(a, b));
        }
    }

    return 0;
}