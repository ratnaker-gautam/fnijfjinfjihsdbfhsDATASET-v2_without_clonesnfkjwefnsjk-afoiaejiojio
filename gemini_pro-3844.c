//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define CONFIG_BITWISE_OPERATIONS 1

#if CONFIG_BITWISE_OPERATIONS

typedef enum {
    BITWISE_AND = 0,
    BITWISE_OR = 1,
    BITWISE_XOR = 2,
    BITWISE_NOT = 3,
    BITWISE_LSHIFT = 4,
    BITWISE_RSHIFT = 5
} bitwise_operation_t;

int main() {
    // Initialize two 32-bit integers
    int a = 0x12345678;
    int b = 0x87654321;

    // Perform bitwise operations based on the CONFIG_BITWISE_OPERATIONS configuration
    int result;
    switch (CONFIG_BITWISE_OPERATIONS) {
        case BITWISE_AND:
            result = a & b;
            printf("Bitwise AND: 0x%08x\n", result);
            break;
        case BITWISE_OR:
            result = a | b;
            printf("Bitwise OR: 0x%08x\n", result);
            break;
        case BITWISE_XOR:
            result = a ^ b;
            printf("Bitwise XOR: 0x%08x\n", result);
            break;
        case BITWISE_NOT:
            result = ~a;
            printf("Bitwise NOT: 0x%08x\n", result);
            break;
        case BITWISE_LSHIFT:
            result = a << 2;
            printf("Bitwise Left Shift: 0x%08x\n", result);
            break;
        case BITWISE_RSHIFT:
            result = a >> 3;
            printf("Bitwise Right Shift: 0x%08x\n", result);
            break;
        default:
            printf("Invalid bitwise operation configuration\n");
            return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

#endif // CONFIG_BITWISE_OPERATIONS