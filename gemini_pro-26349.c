//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Define a custom data type for representing large integers.
typedef struct {
    uint32_t low;
    uint32_t high;
} BigInt;

// Define a function to add two BigInt structs.
BigInt addBigInts(BigInt a, BigInt b) {
    BigInt sum;
    uint64_t carry = 0;

    // Add the low 32 bits of the two integers.
    sum.low = a.low + b.low;

    // If the sum is greater than 2^32, carry the extra bit to the high 32 bits.
    if (sum.low < a.low) {
        carry = 1;
    }

    // Add the high 32 bits of the two integers, plus the carry.
    sum.high = a.high + b.high + carry;

    // Return the sum.
    return sum;
}

// Define a function to multiply two BigInt structs.
BigInt multiplyBigInts(BigInt a, BigInt b) {
    BigInt product;
    uint64_t tmp;

    // Initialize the product to zero.
    product.low = 0;
    product.high = 0;

    // Multiply the low 32 bits of the two integers.
    tmp = (uint64_t)a.low * (uint64_t)b.low;
    product.low = tmp & 0xFFFFFFFF;

    // Multiply the low 32 bits of the first integer by the high 32 bits of the second integer.
    tmp = (uint64_t)a.low * (uint64_t)b.high;
    product.high += tmp >> 32;
    product.low += tmp & 0xFFFFFFFF;

    // Multiply the high 32 bits of the first integer by the low 32 bits of the second integer.
    tmp = (uint64_t)a.high * (uint64_t)b.low;
    product.high += tmp >> 32;
    product.low += tmp & 0xFFFFFFFF;

    // Multiply the high 32 bits of the two integers.
    tmp = (uint64_t)a.high * (uint64_t)b.high;
    product.high += tmp >> 32;

    // Return the product.
    return product;
}

// Define a function to print a BigInt struct.
void printBigInt(BigInt a) {
    // Print the high 32 bits of the integer.
    printf("%u", a.high);

    // Print the low 32 bits of the integer.
    printf("%08u", a.low);
}

int main() {
    // Create two BigInt structs.
    BigInt a = {0x12345678, 0x9ABCDEF0};
    BigInt b = {0xFEDCBA98, 0x76543210};

    // Add the two BigInt structs.
    BigInt sum = addBigInts(a, b);

    // Print the sum.
    printf("The sum of a and b is: ");
    printBigInt(sum);
    printf("\n");

    // Multiply the two BigInt structs.
    BigInt product = multiplyBigInts(a, b);

    // Print the product.
    printf("The product of a and b is: ");
    printBigInt(product);
    printf("\n");

    return 0;
}