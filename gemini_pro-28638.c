//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

typedef unsigned char uchar;

// Swaps the values of two variables using bitwise operations
#define SWAP(a, b) do { a ^= b; b ^= a; a ^= b; } while (0)

// Reverses the bits of a variable using bitwise operations
uchar reverse_bits(uchar num) {
    uchar reversed = 0;
    for (int i = 0; i < 8; i++) {
        reversed |= ((num >> i) & 1) << (7 - i);
    }
    return reversed;
}

// Computes the parity of a variable using bitwise operations
uchar parity(uchar num) {
    uchar parity = 0;
    while (num) {
        parity ^= num & 1;
        num >>= 1;
    }
    return parity;
}

// Extracts the nth bit from a variable using bitwise operations
uchar get_bit(uchar num, int n) {
    return (num >> n) & 1;
}

// Sets the nth bit of a variable to 1 using bitwise operations
uchar set_bit(uchar num, int n) {
    return num | (1 << n);
}

// Clears the nth bit of a variable to 0 using bitwise operations
uchar clear_bit(uchar num, int n) {
    return num & ~(1 << n);
}

// Toggles the nth bit of a variable using bitwise operations
uchar toggle_bit(uchar num, int n) {
    return num ^ (1 << n);
}

// Rotates the bits of a variable left by n positions using bitwise operations
uchar rotate_left(uchar num, int n) {
    return (num << n) | (num >> (8 - n));
}

// Rotates the bits of a variable right by n positions using bitwise operations
uchar rotate_right(uchar num, int n) {
    return (num >> n) | (num << (8 - n));
}

// Computes the Gray code of a variable using bitwise operations
uchar gray_code(uchar num) {
    return num ^ (num >> 1);
}

int main() {
    // Initialize a variable
    uchar num = 0x5A;

    // Print the original value of the variable
    printf("Original value: %02X\n", num);

    // Swap the values of two variables using bitwise operations
    uchar a = 10, b = 20;
    printf("Before swap: a = %d, b = %d\n", a, b);
    SWAP(a, b);
    printf("After swap: a = %d, b = %d\n", a, b);

    // Reverse the bits of a variable using bitwise operations
    uchar reversed = reverse_bits(num);
    printf("Reversed bits: %02X\n", reversed);

    // Compute the parity of a variable using bitwise operations
    uchar parity_result = parity(num);
    printf("Parity: %d\n", parity_result);

    // Extract the nth bit from a variable using bitwise operations
    int bit_position = 3;
    uchar bit_value = get_bit(num, bit_position);
    printf("Bit %d: %d\n", bit_position, bit_value);

    // Set the nth bit of a variable to 1 using bitwise operations
    uchar set_result = set_bit(num, bit_position);
    printf("Set bit %d to 1: %02X\n", bit_position, set_result);

    // Clear the nth bit of a variable to 0 using bitwise operations
    uchar clear_result = clear_bit(num, bit_position);
    printf("Clear bit %d to 0: %02X\n", bit_position, clear_result);

    // Toggle the nth bit of a variable using bitwise operations
    uchar toggle_result = toggle_bit(num, bit_position);
    printf("Toggle bit %d: %02X\n", bit_position, toggle_result);

    // Rotate the bits of a variable left by n positions using bitwise operations
    int rotate_left_amount = 3;
    uchar rotate_left_result = rotate_left(num, rotate_left_amount);
    printf("Rotate left by %d positions: %02X\n", rotate_left_amount, rotate_left_result);

    // Rotate the bits of a variable right by n positions using bitwise operations
    int rotate_right_amount = 3;
    uchar rotate_right_result = rotate_right(num, rotate_right_amount);
    printf("Rotate right by %d positions: %02X\n", rotate_right_amount, rotate_right_result);

    // Compute the Gray code of a variable using bitwise operations
    uchar gray_code_result = gray_code(num);
    printf("Gray code: %02X\n", gray_code_result);

    return 0;
}