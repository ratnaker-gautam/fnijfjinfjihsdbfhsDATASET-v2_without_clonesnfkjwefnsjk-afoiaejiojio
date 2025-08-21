//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BITS 32

// Generate a random bitstring
void generate_bitstring(int *bitstring, int len) {
    srand(time(NULL));
    for (int i = 0; i < len; i++) {
        bitstring[i] = (rand() % 2) ? 1 : 0;
    }
}

// Perform a bitwise AND operation on two bitstrings
void bitwise_and(int *a, int *b, int len) {
    for (int i = 0; i < len; i++) {
        a[i] &= b[i];
    }
}

// Perform a bitwise OR operation on two bitstrings
void bitwise_or(int *a, int *b, int len) {
    for (int i = 0; i < len; i++) {
        a[i] |= b[i];
    }
}

// Perform a bitwise XOR operation on two bitstrings
void bitwise_xor(int *a, int *b, int len) {
    for (int i = 0; i < len; i++) {
        a[i] ^= b[i];
    }
}

// Calculate the hamming distance between two bitstrings
int hamming_distance(int *a, int *b, int len) {
    int distance = 0;
    for (int i = 0; i < len; i++) {
        if (a[i] != b[i]) {
            distance++;
        }
    }
    return distance;
}

int main() {
    int bitstring1[BITS];
    int bitstring2[BITS];
    int len = BITS;

    // Generate two random bitstrings
    generate_bitstring(bitstring1, len);
    generate_bitstring(bitstring2, len);

    // Perform bitwise operations
    bitwise_and(bitstring1, bitstring2, len);
    bitwise_or(bitstring1, bitstring2, len);
    bitwise_xor(bitstring1, bitstring2, len);

    // Calculate the hamming distance between the bitstrings
    int distance = hamming_distance(bitstring1, bitstring2, len);

    // Print the results
    printf("Bitwise AND: ");
    print_bitstring(bitstring1, len);
    printf("\nBitwise OR: ");
    print_bitstring(bitstring2, len);
    printf("\nBitwise XOR: ");
    print_bitstring(bitstring1, len);
    printf("\nHamming Distance: %d\n", distance);

    return 0;
}

void print_bitstring(int *bitstring, int len) {
    for (int i = 0; i < len; i++) {
        if (bitstring[i] == 1) {
            printf("1");
        } else {
            printf("0");
        }
    }
    printf("\n");
}