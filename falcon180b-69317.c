//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

// Function to generate a random bit pattern
void generateRandomPattern(int pattern[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        pattern[i] = rand() % 2;
    }
}

// Function to print a bit pattern
void printPattern(int pattern[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d", pattern[i]);
    }
    printf("\n");
}

// Function to perform bitwise operations
void bitwiseOperations(int pattern1[], int pattern2[], int result[], int size) {
    // Bitwise AND operation
    for (int i = 0; i < size; i++) {
        result[i] = pattern1[i] & pattern2[i];
    }
    printPattern(result, size);

    // Bitwise OR operation
    for (int i = 0; i < size; i++) {
        result[i] = pattern1[i] | pattern2[i];
    }
    printPattern(result, size);

    // Bitwise XOR operation
    for (int i = 0; i < size; i++) {
        result[i] = pattern1[i] ^ pattern2[i];
    }
    printPattern(result, size);

    // Bitwise NOT operation
    for (int i = 0; i < size; i++) {
        result[i] = ~pattern1[i];
    }
    printPattern(result, size);

    // Bitwise left shift operation
    for (int i = 0; i < size; i++) {
        result[i] = pattern1[i] << 2;
    }
    printPattern(result, size);

    // Bitwise right shift operation
    for (int i = 0; i < size; i++) {
        result[i] = pattern1[i] >> 2;
    }
    printPattern(result, size);
}

int main() {
    int pattern1[SIZE], pattern2[SIZE], result[SIZE];

    // Generate random bit patterns
    generateRandomPattern(pattern1, SIZE);
    generateRandomPattern(pattern2, SIZE);

    // Perform bitwise operations
    bitwiseOperations(pattern1, pattern2, result, SIZE);

    return 0;
}