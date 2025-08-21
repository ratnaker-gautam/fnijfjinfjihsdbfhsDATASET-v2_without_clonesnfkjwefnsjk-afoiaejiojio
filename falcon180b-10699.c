//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: secure
#include <stdio.h>
#include <stdint.h>

#define NUM_BITS 8
#define NUM_BYTES (NUM_BITS / 8)

void print_bits(uint8_t byte) {
    for (int i = 7; i >= 0; i--) {
        printf("%d", (byte >> i) & 1);
    }
    printf("\n");
}

int main() {
    uint8_t input1 = 0b10101010;
    uint8_t input2 = 0b01010101;

    printf("Input 1: ");
    print_bits(input1);

    printf("Input 2: ");
    print_bits(input2);

    // Bitwise OR
    uint8_t result1 = input1 | input2;
    printf("Result 1: ");
    print_bits(result1);

    // Bitwise AND
    uint8_t result2 = input1 & input2;
    printf("Result 2: ");
    print_bits(result2);

    // Bitwise XOR
    uint8_t result3 = input1 ^ input2;
    printf("Result 3: ");
    print_bits(result3);

    // Bitwise NOT
    uint8_t result4 = ~input1;
    printf("Result 4: ");
    print_bits(result4);

    // Bitwise shift left
    uint8_t result5 = input1 << 3;
    printf("Result 5: ");
    print_bits(result5);

    // Bitwise shift right
    uint8_t result6 = input1 >> 2;
    printf("Result 6: ");
    print_bits(result6);

    return 0;
}