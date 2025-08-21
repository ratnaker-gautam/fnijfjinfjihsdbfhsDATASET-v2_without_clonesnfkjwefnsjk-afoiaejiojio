//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: inquisitive
#include <stdio.h>

int main() {
    // Bitwise operations are a powerful tool for manipulating data at the bit level.
    // They can be used to perform various operations, such as checking for certain conditions,
    // setting or clearing bits, and performing arithmetic operations.

    // Let's start with a simple example. Suppose we have two numbers, 5 and 3.
    // We can represent these numbers in binary as follows:

    // 5 = 0101
    // 3 = 0011

    // Now, let's say we want to check if the least significant bit of 5 is set.
    // We can do this using the bitwise AND operator (&). The AND operator returns 1
    // if both bits are 1, and 0 otherwise.

    // So, if we perform the following operation:

    // 5 & 1

    // we will get the following result:

    // 0101 & 0001 = 0001

    // This tells us that the least significant bit of 5 is set.

    // We can also use the bitwise OR operator (|) to set bits. For example, if we want
    // to set the second least significant bit of 5, we can do the following:

    // 5 | 2

    // This will give us the following result:

    // 0101 | 0010 = 0111

    // Now, the second least significant bit of 5 is set.

    // The bitwise XOR operator (^) can be used to toggle bits. For example, if we want
    // to toggle the third least significant bit of 5, we can do the following:

    // 5 ^ 4

    // This will give us the following result:

    // 0101 ^ 0100 = 0001

    // Now, the third least significant bit of 5 is toggled.

    // The bitwise NOT operator (~) can be used to invert all the bits in a number.
    // For example, if we want to invert all the bits in 5, we can do the following:

    // ~5

    // This will give us the following result:

    // ~0101 = 1010

    // Now, all the bits in 5 are inverted.

    // Bitwise operations are a powerful tool that can be used to perform a variety of
    // operations on data at the bit level. They are often used in low-level programming,
    // such as operating system kernels and embedded systems.

    return 0;
}