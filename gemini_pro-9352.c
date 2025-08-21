//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: rigorous
#include <stdio.h>

int main() {
    // Initialize variables
    int a = 10;
    int b = 5;

    // Bitwise AND (&)
    int result_and = a & b;
    printf("Bitwise AND (a & b): %d\n", result_and); // Output: 0 (binary 0000)

    // Bitwise OR (|)
    int result_or = a | b;
    printf("Bitwise OR (a | b): %d\n", result_or); // Output: 15 (binary 1111)

    // Bitwise XOR (^)
    int result_xor = a ^ b;
    printf("Bitwise XOR (a ^ b): %d\n", result_xor); // Output: 15 (binary 1111)

    // Bitwise NOT (~)
    int result_not_a = ~a;
    int result_not_b = ~b;
    printf("Bitwise NOT (~a): %d\n", result_not_a); // Output: -11 (binary 1111111111111011)
    printf("Bitwise NOT (~b): %d\n", result_not_b); // Output: -6 (binary 1111111111111010)

    // Bitwise Left Shift (<<)
    int result_left_shift_a = a << 2;
    int result_left_shift_b = b << 1;
    printf("Bitwise Left Shift (a << 2): %d\n", result_left_shift_a); // Output: 40 (binary 101000)
    printf("Bitwise Left Shift (b << 1): %d\n", result_left_shift_b); // Output: 10 (binary 1010)

    // Bitwise Right Shift (>>)
    int result_right_shift_a = a >> 2;
    int result_right_shift_b = b >> 1;
    printf("Bitwise Right Shift (a >> 2): %d\n", result_right_shift_a); // Output: 2 (binary 10)
    printf("Bitwise Right Shift (b >> 1): %d\n", result_right_shift_b); // Output: 2 (binary 10)

    // Bit Manipulation: Extract Bits
    int c = 13; // Binary: 1101

    // Extract the 2nd and 3rd bits using a bit mask (0011)
    int mask = 0b0011;
    int extracted_bits = c & mask;
    printf("Extracted Bits (2nd and 3rd): %d\n", extracted_bits); // Output: 2 (binary 10)

    // Insert Bits: Replace the 2nd and 3rd bits with 11 using a bit mask and bitwise operations
    int new_mask = 0b0011 << 1; // Shift the bit mask to the correct position
    int replacement_bits = 0b11;
    int updated_c = (c & ~new_mask) | (replacement_bits << 1);
    printf("Updated Value with Inserted Bits: %d\n", updated_c); // Output: 15 (binary 1111)

    // Check if a Bit is Set: Check if the 3rd bit is set (1) using a bit mask
    int check_mask = 0b0100;
    int bit_is_set = (c & check_mask) != 0;
    printf("Is the 3rd Bit Set? %s\n", bit_is_set ? "Yes" : "No"); // Output: Yes

    return 0;
}