//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
long long factorial(int n);
void writeFactorialsToFile(const char *filename);
void writeFibonacciToFile(const char *filename);
void readFromFile(const char *filename);

int main() {
    const char *filename = "math_operations.txt";

    // Write factorials and Fibonacci numbers to the file
    writeFactorialsToFile(filename);
    writeFibonacciToFile(filename);
    
    // Read and display the contents of the file
    readFromFile(filename);

    return 0;
}

// Function to calculate factorial
long long factorial(int n) {
    if (n < 0) return -1; // Undefined for negative numbers
    if (n == 0) return 1; // Base case: 0! is 1
    return n * factorial(n - 1); // Recursive step
}

// Function to write factorials from 1 to 10 into a file
void writeFactorialsToFile(const char *filename) {
    FILE *file = fopen(filename, "w"); // Open file in write mode
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        exit(1);
    }

    fprintf(file, "Factorials:\n");
    for (int i = 1; i <= 10; i++) {
        fprintf(file, "%d! = %lld\n", i, factorial(i));
    }

    fclose(file); // Close the file
}

// Function to write the first 10 Fibonacci numbers into a file
void writeFibonacciToFile(const char *filename) {
    FILE *file = fopen(filename, "a"); // Open file in append mode
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        exit(1);
    }

    fprintf(file, "\nFibonacci Series:\n");
    int a = 0, b = 1, next;
    for (int i = 0; i < 10; i++) {
        fprintf(file, "Fibonacci(%d) = %d\n", i, a);
        next = a + b; // Sum of the last two numbers
        a = b;
        b = next;
    }

    fclose(file); // Close the file
}

// Function to read from the file and display the contents
void readFromFile(const char *filename) {
    FILE *file = fopen(filename, "r"); // Open file in read mode
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        exit(1);
    }

    char ch;
    printf("\nContents of the file:\n");
    while ((ch = fgetc(file)) != EOF) {
        putchar(ch); // Print each character
    }

    fclose(file); // Close the file
}