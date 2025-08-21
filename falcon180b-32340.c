//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: recursive
#include <stdio.h>

// Function to print binary representation of a number
void printBinary(int n) {
    if (n == 0)
        return;
    printBinary(n >> 1);
    printf("%d", n & 1);
}

int main() {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    // Recursive function to perform bitwise operations
    void bitwiseOperations(int n) {
        printBinary(n);
        printf("\n");

        // Bitwise AND
        int result = n & (n >> 1);
        printf("Bitwise AND: %d\n", result);

        // Bitwise OR
        result = n | (n >> 1);
        printf("Bitwise OR: %d\n", result);

        // Bitwise XOR
        result = n ^ (n >> 1);
        printf("Bitwise XOR: %d\n", result);

        // Bitwise NOT
        result = ~n;
        printf("Bitwise NOT: %d\n", result);

        // Left shift
        result = n << 1;
        printf("Left shift by 1: %d\n", result);

        // Right shift
        result = n >> 1;
        printf("Right shift by 1: %d\n", result);
    }

    // Call the recursive function
    bitwiseOperations(n);

    return 0;
}