//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: detailed
#include <stdio.h>

/*
 * This program demonstrates various bitwise operations in C.
 * It includes examples of bitwise AND, OR, XOR, NOT, left shift,
 * right shift, and bitwise complement operations.
 */

// Example 1: Bitwise AND operation
int bitwise_and(int a, int b) {
    return a & b;
}

// Example 2: Bitwise OR operation
int bitwise_or(int a, int b) {
    return a | b;
}

// Example 3: Bitwise XOR operation
int bitwise_xor(int a, int b) {
    return a ^ b;
}

// Example 4: Bitwise NOT operation
int bitwise_not(int a) {
    return ~a;
}

// Example 5: Left shift operation
int left_shift(int a, int n) {
    return a << n;
}

// Example 6: Right shift operation
int right_shift(int a, int n) {
    return a >> n;
}

// Example 7: Bitwise complement operation
int bitwise_complement(int a) {
    return ~a;
}

int main() {
    // Example 1: Bitwise AND operation
    int a = 5;
    int b = 3;
    int result = bitwise_and(a, b);
    printf("Result of bitwise AND operation: %d\n", result);

    // Example 2: Bitwise OR operation
    a = 5;
    b = 7;
    result = bitwise_or(a, b);
    printf("Result of bitwise OR operation: %d\n", result);

    // Example 3: Bitwise XOR operation
    a = 5;
    b = 7;
    result = bitwise_xor(a, b);
    printf("Result of bitwise XOR operation: %d\n", result);

    // Example 4: Bitwise NOT operation
    a = 5;
    result = bitwise_not(a);
    printf("Result of bitwise NOT operation: %d\n", result);

    // Example 5: Left shift operation
    a = 5;
    int n = 2;
    result = left_shift(a, n);
    printf("Result of left shift operation: %d\n", result);

    // Example 6: Right shift operation
    a = 5;
    n = 2;
    result = right_shift(a, n);
    printf("Result of right shift operation: %d\n", result);

    // Example 7: Bitwise complement operation
    a = 5;
    result = bitwise_complement(a);
    printf("Result of bitwise complement operation: %d\n", result);

    return 0;
}

/*
Sample Output:
Result of bitwise AND operation: 1
Result of bitwise OR operation: 7
Result of bitwise XOR operation: 6
Result of bitwise NOT operation: -6
Result of left shift operation: 20
Result of right shift operation: 1
Result of bitwise complement operation: -6
*/