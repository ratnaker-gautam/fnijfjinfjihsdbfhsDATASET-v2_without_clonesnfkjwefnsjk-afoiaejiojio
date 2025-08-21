//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>

#define NUM_BITS 32
#define NUM_BYTES 4

// Function to print binary representation of a number
void print_binary(unsigned int num) {
    for (int i = NUM_BITS - 1; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
    printf("\n");
}

// Function to perform bitwise operations
void bitwise_operations(unsigned int num1, unsigned int num2) {
    printf("Bitwise operations on %d and %d:\n", num1, num2);

    // Bitwise AND
    unsigned int result1 = num1 & num2;
    printf("Bitwise AND: ");
    print_binary(result1);

    // Bitwise OR
    unsigned int result2 = num1 | num2;
    printf("Bitwise OR: ");
    print_binary(result2);

    // Bitwise XOR
    unsigned int result3 = num1 ^ num2;
    printf("Bitwise XOR: ");
    print_binary(result3);

    // Bitwise NOT
    unsigned int result4 = ~num1;
    printf("Bitwise NOT: ");
    print_binary(result4);

    // Bitwise left shift
    unsigned int result5 = num1 << 4;
    printf("Bitwise left shift by 4: ");
    print_binary(result5);

    // Bitwise right shift
    unsigned int result6 = num1 >> 4;
    printf("Bitwise right shift by 4: ");
    print_binary(result6);
}

int main() {
    // Example usage
    bitwise_operations(0b10101010, 0b11110000);

    return 0;
}