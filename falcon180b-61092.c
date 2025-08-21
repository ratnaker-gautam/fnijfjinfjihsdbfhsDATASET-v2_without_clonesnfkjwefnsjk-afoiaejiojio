//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

int main() {
    char input[SIZE];
    int len, i;

    printf("Enter a string: ");
    fgets(input, SIZE, stdin);
    len = strlen(input);

    // Bitwise OR operation
    for (i = 0; i < len; i++) {
        input[i] |= 0x20;
    }
    printf("OR operation:\n%s\n", input);

    // Bitwise AND operation
    for (i = 0; i < len; i++) {
        input[i] &= ~0x20;
    }
    printf("AND operation:\n%s\n", input);

    // Bitwise XOR operation
    for (i = 0; i < len; i++) {
        input[i] ^= 0x20;
    }
    printf("XOR operation:\n%s\n", input);

    // Bitwise NOT operation
    for (i = 0; i < len; i++) {
        input[i] = ~input[i];
    }
    printf("NOT operation:\n%s\n", input);

    // Bitwise left shift operation
    for (i = 0; i < len; i++) {
        input[i] = input[i] << 2;
    }
    printf("Left shift operation:\n%s\n", input);

    // Bitwise right shift operation
    for (i = 0; i < len; i++) {
        input[i] = input[i] >> 2;
    }
    printf("Right shift operation:\n%s\n", input);

    return 0;
}