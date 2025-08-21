//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 20
#define BITS 8

// Function to generate random numbers
void generateRandomNumbers(int numbers[], int size) {
    for (int i = 0; i < size; i++) {
        numbers[i] = rand() % 256; // Random number between 0 and 255
    }
}

// Function to display numbers in binary format
void printBinary(int number) {
    for (int i = BITS - 1; i >= 0; i--) {
        printf("%d", (number >> i) & 1);
    }
}

// Function to perform bitwise AND operation
void bitwiseAnd(int numbers[], int size) {
    int result = numbers[0];
    for (int i = 1; i < size; i++) {
        result &= numbers[i];
    }
    printf("Bitwise AND result: ");
    printBinary(result);
    printf(" (%d)\n", result);
}

// Function to perform bitwise OR operation
void bitwiseOr(int numbers[], int size) {
    int result = numbers[0];
    for (int i = 1; i < size; i++) {
        result |= numbers[i];
    }
    printf("Bitwise OR result: ");
    printBinary(result);
    printf(" (%d)\n", result);
}

// Function to perform bitwise XOR operation
void bitwiseXor(int numbers[], int size) {
    int result = numbers[0];
    for (int i = 1; i < size; i++) {
        result ^= numbers[i];
    }
    printf("Bitwise XOR result: ");
    printBinary(result);
    printf(" (%d)\n", result);
}

// Function to perform bitwise NOT operation
void bitwiseNot(int numbers[], int size) {
    printf("Bitwise NOT results:\n");
    for (int i = 0; i < size; i++) {
        int result = ~numbers[i];
        printf("~");
        printBinary(numbers[i]);
        printf(" = ");
        printBinary(result);
        printf(" (%d)\n", result);
    }
}

// Function to shift bits left
void shiftLeft(int numbers[], int size) {
    printf("Left shift results:\n");
    for (int i = 0; i < size; i++) {
        int result = numbers[i] << 1;
        printf("%d << 1 = ", numbers[i]);
        printBinary(numbers[i]);
        printf(" = ");
        printBinary(result);
        printf(" (%d)\n", result);
    }
}

// Function to shift bits right
void shiftRight(int numbers[], int size) {
    printf("Right shift results:\n");
    for (int i = 0; i < size; i++) {
        int result = numbers[i] >> 1;
        printf("%d >> 1 = ", numbers[i]);
        printBinary(numbers[i]);
        printf(" = ");
        printBinary(result);
        printf(" (%d)\n", result);
    }
}

// Function to print statistical results
void printStats(int numbers[], int size) {
    int sum = 0;
    int min = numbers[0];
    int max = numbers[0];

    for (int i = 0; i < size; i++) {
        sum += numbers[i];
        if (numbers[i] < min) min = numbers[i];
        if (numbers[i] > max) max = numbers[i];
    }

    printf("Statistics of generated numbers:\n");
    printf("Sum: %d\n", sum);
    printf("Mean: %.2f\n", (double)sum / size);
    printf("Minimum: %d\n", min);
    printf("Maximum: %d\n", max);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int numbers[MAX_NUMBERS];
    generateRandomNumbers(numbers, MAX_NUMBERS);

    printf("Generated Numbers:\n");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printBinary(numbers[i]);
        printf(" (%d)\n", numbers[i]);
    }

    printf("\nPerforming Bitwise Operations:\n");
    bitwiseAnd(numbers, MAX_NUMBERS);
    bitwiseOr(numbers, MAX_NUMBERS);
    bitwiseXor(numbers, MAX_NUMBERS);
    bitwiseNot(numbers, MAX_NUMBERS);
    shiftLeft(numbers, MAX_NUMBERS);
    shiftRight(numbers, MAX_NUMBERS);

    printf("\n");
    printStats(numbers, MAX_NUMBERS);

    return 0;
}