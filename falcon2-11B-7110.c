//Falcon2-11B DATASET v1.0 Category: Bitwise operations ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Function to print the binary representation of a number
void printBinary(int n) {
    int i = 0;
    while (n!= 0) {
        printf("%d", n % 2);
        n /= 2;
        i++;
    }
    printf("\n");
}

// Function to perform bitwise AND operation
int bitwiseAnd(int a, int b) {
    return a & b;
}

// Function to perform bitwise OR operation
int bitwiseOr(int a, int b) {
    return a | b;
}

// Function to perform bitwise XOR operation
int bitwiseXor(int a, int b) {
    return a ^ b;
}

// Function to perform bitwise NOT operation
int bitwiseNot(int a) {
    return ~a;
}

int main() {
    int num1 = 5;
    int num2 = 7;

    printf("Binary representation of num1: %d\n", num1);
    printBinary(num1);

    printf("Binary representation of num2: %d\n", num2);
    printBinary(num2);

    printf("Bitwise AND of num1 and num2: %d\n", bitwiseAnd(num1, num2));

    printf("Bitwise OR of num1 and num2: %d\n", bitwiseOr(num1, num2));

    printf("Bitwise XOR of num1 and num2: %d\n", bitwiseXor(num1, num2));

    printf("Bitwise NOT of num1: %d\n", bitwiseNot(num1));

    return 0;
}