//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Function prototypes
void readFile(const char *filename);
void divideNumbers(int numerator, int denominator);
void allocateMemory(int size);

int main() {
    const char *filename = "data.txt";
    printf("=== Error Handling Example ===\n");

    // 1. Read a file
    printf("Attempting to read file '%s'...\n", filename);
    readFile(filename);

    // 2. Divide numbers with error handling
    int numerator = 10;
    int denominator = 0;
    printf("Trying to divide %d by %d...\n", numerator, denominator);
    divideNumbers(numerator, denominator);

    // 3. Memory allocation with error handling
    int size = 20;
    printf("Attempting to allocate memory for an array of size %d...\n", size);
    allocateMemory(size);

    printf("Program completed successfully!\n");
    return 0;
}

// A function to read a file
void readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char buffer[MAX_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("Read: %s", buffer);
    }

    if (ferror(file)) {
        perror("Error reading file");
    }

    fclose(file);
}

// A function to divide two numbers with error handling
void divideNumbers(int numerator, int denominator) {
    if (denominator == 0) {
        fprintf(stderr, "Error: Division by zero is not allowed!\n");
        return;
    }
    float result = (float)numerator / denominator;
    printf("Result of division: %f\n", result);
}

// A function to allocate memory and check for errors
void allocateMemory(int size) {
    if (size <= 0) {
        fprintf(stderr, "Error: Size must be greater than zero!\n");
        return;
    }

    int *array = (int *)malloc(size * sizeof(int));
    if (!array) {
        perror("Error allocating memory");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++) {
        array[i] = i * i; // Initialize the array with squares
    }

    printf("Memory allocated and initialized successfully:\n");
    for (int i = 0; i < size; i++) {
        printf("array[%d] = %d\n", i, array[i]);
    }

    free(array); // Free allocated memory
}