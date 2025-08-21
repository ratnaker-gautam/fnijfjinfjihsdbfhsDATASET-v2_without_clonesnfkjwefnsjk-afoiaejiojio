//Falcon2-11B DATASET v1.0 Category: Bitwise operations ; Style: ultraprecise
#include <stdio.h>

// Define a function that performs a bitwise AND operation
void and(int a, int b) {
    // Perform the bitwise AND operation
    int result = a & b;

    // Print the result
    printf("The result of the bitwise AND operation is: %d\n", result);
}

// Define a function that performs a bitwise OR operation
void or(int a, int b) {
    // Perform the bitwise OR operation
    int result = a | b;

    // Print the result
    printf("The result of the bitwise OR operation is: %d\n", result);
}

// Define a function that performs a bitwise XOR operation
void xor(int a, int b) {
    // Perform the bitwise XOR operation
    int result = a ^ b;

    // Print the result
    printf("The result of the bitwise XOR operation is: %d\n", result);
}

// Define a function that performs a bitwise NOT operation
void not(int a) {
    // Perform the bitwise NOT operation
    int result = ~a;

    // Print the result
    printf("The result of the bitwise NOT operation is: %d\n", result);
}

int main() {
    // Perform bitwise AND operation
    and(5, 3);

    // Perform bitwise OR operation
    or(10, 5);

    // Perform bitwise XOR operation
    xor(4, 2);

    // Perform bitwise NOT operation
    not(7);

    return 0;
}