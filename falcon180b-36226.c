//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define NUM_BITS 32
#define NUM_BYTES 4

void print_binary(uint32_t num) {
    char binary[NUM_BITS + 1];
    binary[NUM_BITS] = '\0';
    uint32_t i = NUM_BITS;
    while (i-- > 0) {
        binary[i] = (num & 1) + '0';
        num >>= 1;
    }
    printf("%s\n", binary);
}

void print_bytes(uint8_t* bytes, int num_bytes) {
    for (int i = 0; i < num_bytes; i++) {
        printf("%02X ", bytes[i]);
    }
    printf("\n");
}

int main() {
    uint32_t num1 = 0x12345678;
    uint32_t num2 = 0x87654321;
    uint32_t result;

    // Bitwise AND
    result = num1 & num2;
    printf("Bitwise AND:\n");
    print_binary(num1);
    print_binary(num2);
    print_binary(result);

    // Bitwise OR
    result = num1 | num2;
    printf("Bitwise OR:\n");
    print_binary(num1);
    print_binary(num2);
    print_binary(result);

    // Bitwise XOR
    result = num1 ^ num2;
    printf("Bitwise XOR:\n");
    print_binary(num1);
    print_binary(num2);
    print_binary(result);

    // Bitwise NOT
    result = ~num1;
    printf("Bitwise NOT:\n");
    print_binary(num1);
    print_binary(result);

    // Bitwise left shift
    result = num1 << 4;
    printf("Bitwise left shift:\n");
    print_binary(num1);
    print_binary(result);

    // Bitwise right shift
    result = num1 >> 4;
    printf("Bitwise right shift:\n");
    print_binary(num1);
    print_binary(result);

    // Bitwise right shift with zero extension
    result = num1 >> 4;
    printf("Bitwise right shift with zero extension:\n");
    print_binary(num1);
    print_binary(result);

    // Bitwise right shift with sign extension
    result = (int32_t)num1 >> 4;
    printf("Bitwise right shift with sign extension:\n");
    print_binary(num1);
    print_binary(result);

    // Bitwise operations on bytes
    uint8_t bytes1[] = {0x12, 0x34, 0x56, 0x78};
    uint8_t bytes2[] = {0x89, 0xAB, 0xCD, 0xEF};
    uint8_t result_bytes[NUM_BYTES];

    result_bytes[0] = bytes1[0] & bytes2[0];
    result_bytes[1] = bytes1[1] | bytes2[1];
    result_bytes[2] = bytes1[2] ^ bytes2[2];
    result_bytes[3] = ~bytes1[3];

    print_bytes(bytes1, NUM_BYTES);
    print_bytes(bytes2, NUM_BYTES);
    print_bytes(result_bytes, NUM_BYTES);

    return 0;
}