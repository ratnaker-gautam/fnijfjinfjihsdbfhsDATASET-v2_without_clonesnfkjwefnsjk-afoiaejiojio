//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: rigorous
#include <stdio.h>

// Function to swap two bits in a number
int swapBits(int n, int i, int j) {
    // Create a bitmask with the ith and jth bits set to 1
    int bitmask = (1 << i) | (1 << j);

    // XOR the number with the bitmask to swap the ith and jth bits
    return n ^ bitmask;
}

// Function to count the number of set bits in a number
int countSetBits(int n) {
    int count = 0;

    // Iterate over each bit in the number
    while (n > 0) {
        // Check if the least significant bit is set
        if (n & 1) {
            count++;
        }

        // Shift the number right by 1 bit
        n >>= 1;
    }

    return count;
}

// Function to check if two numbers are power of 2
int isPowerOfTwo(int n) {
    return (n && !(n & (n - 1)));
}

// Function to find the minimum number of flips to convert a number to a power of 2
int minFlipsToPowerOfTwo(int n) {
    int count = 0;

    // Iterate over each bit in the number
    while (n > 0) {
        // Check if the least significant bit is not set
        if (!(n & 1)) {
            count++;
        }

        // Shift the number right by 1 bit
        n >>= 1;
    }

    return count;
}

int main() {
    // Swap the 2nd and 4th bits in a number
    int n = swapBits(15, 2, 4);
    printf("Swapped bits: %d\n", n);

    // Count the number of set bits in a number
    n = 15;
    int count = countSetBits(n);
    printf("Number of set bits: %d\n", count);

    // Check if a number is power of 2
    n = 16;
    int isPower = isPowerOfTwo(n);
    printf("Is power of 2: %d\n", isPower);

    // Find the minimum number of flips to convert a number to a power of 2
    n = 15;
    int minFlips = minFlipsToPowerOfTwo(n);
    printf("Minimum number of flips: %d\n", minFlips);

    return 0;
}