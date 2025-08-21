//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef enum {
    BITWISE_AND,
    BITWISE_OR,
    BITWISE_XOR,
    BITWISE_NOT,
    BITWISE_LEFT_SHIFT,
    BITWISE_RIGHT_SHIFT,
    BITWISE_SET_BIT,
    BITWISE_CLEAR_BIT,
    BITWISE_TOGGLE_BIT,
} bitwise_operation_t;

uint64_t perform_bitwise_operation(bitwise_operation_t operation, uint64_t a, uint64_t b) {
    switch (operation) {
        case BITWISE_AND:
            return a & b;
        case BITWISE_OR:
            return a | b;
        case BITWISE_XOR:
            return a ^ b;
        case BITWISE_NOT:
            return ~a;
        case BITWISE_LEFT_SHIFT:
            return a << b;
        case BITWISE_RIGHT_SHIFT:
            return a >> b;
        case BITWISE_SET_BIT:
            return a | (1LLU << b);
        case BITWISE_CLEAR_BIT:
            return a & ~(1LLU << b);
        case BITWISE_TOGGLE_BIT:
            return a ^ (1LLU << b);
        default:
            fprintf(stderr, "Invalid bitwise operation: %d\n", operation);
            exit(EXIT_FAILURE);
    }
}

const char *bitwise_operation_names[] = {
    "BITWISE_AND",
    "BITWISE_OR",
    "BITWISE_XOR",
    "BITWISE_NOT",
    "BITWISE_LEFT_SHIFT",
    "BITWISE_RIGHT_SHIFT",
    "BITWISE_SET_BIT",
    "BITWISE_CLEAR_BIT",
    "BITWISE_TOGGLE_BIT",
};

void print_bitwise_operation_result(bitwise_operation_t operation, uint64_t a, uint64_t b, uint64_t result) {
    printf("%s(%llX, %llX) = %llX (0x%llX)\n",
        bitwise_operation_names[operation], a, b, result, result);
}

int main() {
    uint64_t a = 0xABCDEF0123456789;
    uint64_t b = 0x567890ABCDEF01234;

    for (int operation = 0; operation < BITWISE_TOGGLE_BIT; operation++) {
        uint64_t result = perform_bitwise_operation(operation, a, b);
        print_bitwise_operation_result(operation, a, b, result);
    }

    return 0;
}