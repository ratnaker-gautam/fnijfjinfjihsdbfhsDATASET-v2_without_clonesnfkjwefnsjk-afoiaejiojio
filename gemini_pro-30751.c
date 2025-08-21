//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Variables to store binary numbers
    int a, b, c, d;

    // Get binary numbers from the user
    printf("Enter first binary number: ");
    scanf("%d", &a);
    printf("Enter second binary number: ");
    scanf("%d", &b);

    // Perform bitwise AND operation
    c = a & b;
    printf("Bitwise AND: %d\n", c);

    // Perform bitwise OR operation
    d = a | b;
    printf("Bitwise OR: %d\n", d);

    // Perform bitwise XOR operation
    c = a ^ b;
    printf("Bitwise XOR: %d\n", c);

    // Perform bitwise left shift operation
    c = a << 2;
    printf("Bitwise left shift: %d\n", c);

    // Perform bitwise right shift operation
    c = a >> 2;
    printf("Bitwise right shift: %d\n", c);

    // Perform bitwise NOT operation
    c = ~a;
    printf("Bitwise NOT: %d\n", c);

    // Print the binary representation of the results
    printf("Binary representation of a: ");
    printBinary(a);
    printf("Binary representation of b: ");
    printBinary(b);
    printf("Binary representation of c: ");
    printBinary(c);
    printf("Binary representation of d: ");
    printBinary(d);

    return 0;
}

// Function to print the binary representation of a number
void printBinary(int n) {
    int i;
    for (i = 31; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
    }
    printf("\n");
}