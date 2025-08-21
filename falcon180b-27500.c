//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: shape shifting
#include <stdio.h>

#define SHIFT 4
#define MASK 0xF

/* Function to perform bitwise shift operations */
void bitwise_shift(int num, int shift) {
    int mask = MASK << shift;
    num = num << shift;
    num = num | mask;
    printf("Shifted %d by %d positions: %X\n", num, shift, num);
}

/* Function to perform bitwise AND operations */
void bitwise_and(int num1, int num2) {
    int result = num1 & num2;
    printf("Bitwise AND of %X and %X: %X\n", num1, num2, result);
}

/* Function to perform bitwise OR operations */
void bitwise_or(int num1, int num2) {
    int result = num1 | num2;
    printf("Bitwise OR of %X and %X: %X\n", num1, num2, result);
}

/* Function to perform bitwise XOR operations */
void bitwise_xor(int num1, int num2) {
    int result = num1 ^ num2;
    printf("Bitwise XOR of %X and %X: %X\n", num1, num2, result);
}

/* Function to perform bitwise NOT operations */
void bitwise_not(int num) {
    int result = ~num;
    printf("Bitwise NOT of %X: %X\n", num, result);
}

int main() {
    int num1 = 0xAB;
    int num2 = 0xCD;
    int num3 = 0xEF;

    /* Perform bitwise shift operations */
    bitwise_shift(num1, SHIFT);
    bitwise_shift(num2, SHIFT);
    bitwise_shift(num3, SHIFT);

    /* Perform bitwise AND operations */
    bitwise_and(num1, num2);
    bitwise_and(num2, num3);
    bitwise_and(num3, num1);

    /* Perform bitwise OR operations */
    bitwise_or(num1, num2);
    bitwise_or(num2, num3);
    bitwise_or(num3, num1);

    /* Perform bitwise XOR operations */
    bitwise_xor(num1, num2);
    bitwise_xor(num2, num3);
    bitwise_xor(num3, num1);

    /* Perform bitwise NOT operations */
    bitwise_not(num1);
    bitwise_not(num2);
    bitwise_not(num3);

    return 0;
}