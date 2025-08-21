//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: realistic
#include <stdio.h>

int main() {
    // Define a few bitwise operators
    #define AND &
    #define OR |
    #define XOR ^
    #define NOT ~
    #define LSHIFT <<
    #define RSHIFT >>

    // Define a few bitwise flags
    #define FLAG_1 (1 << 0)
    #define FLAG_2 (1 << 1)
    #define FLAG_3 (1 << 2)
    #define FLAG_4 (1 << 3)

    // Define a few bitwise values
    int value1 = 0b10101010;
    int value2 = 0b01010101;

    // Print the original values
    printf("value1: %d (0b%08x)\n", value1, value1);
    printf("value2: %d (0b%08x)\n", value2, value2);

    // Perform a bitwise AND operation
    int result_and = value1 AND value2;

    // Print the result of the AND operation
    printf("result_and: %d (0b%08x)\n", result_and, result_and);

    // Perform a bitwise OR operation
    int result_or = value1 OR value2;

    // Print the result of the OR operation
    printf("result_or: %d (0b%08x)\n", result_or, result_or);

    // Perform a bitwise XOR operation
    int result_xor = value1 XOR value2;

    // Print the result of the XOR operation
    printf("result_xor: %d (0b%08x)\n", result_xor, result_xor);

    // Perform a bitwise NOT operation
    int result_not = NOT value1;

    // Print the result of the NOT operation
    printf("result_not: %d (0b%08x)\n", result_not, result_not);

    // Perform a bitwise LSHIFT operation
    int result_lshift = value1 LSHIFT 2;

    // Print the result of the LSHIFT operation
    printf("result_lshift: %d (0b%08x)\n", result_lshift, result_lshift);

    // Perform a bitwise RSHIFT operation
    int result_rshift = value1 RSHIFT 2;

    // Print the result of the RSHIFT operation
    printf("result_rshift: %d (0b%08x)\n", result_rshift, result_rshift);

    // Perform a bitwise FLAG operation
    int result_flag = value1 | FLAG_2;

    // Print the result of the FLAG operation
    printf("result_flag: %d (0b%08x)\n", result_flag, result_flag);

    // Check if a bitwise flag is set
    if (result_flag & FLAG_2) {
        printf("FLAG_2 is set\n");
    } else {
        printf("FLAG_2 is not set\n");
    }

    return 0;
}