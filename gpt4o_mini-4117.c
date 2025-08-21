//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number in a specified range
int random_in_range(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to perform and print bitwise AND operation
void bitwise_and(int a, int b) {
    printf("Bitwise AND of %d and %d is: %d (in binary: ", a, b, a & b);
    for(int i = 7; i >= 0; i--) {
        printf("%d", (a & (1 << i)) ? 1 : 0);
    }
    printf(" & ");
    for(int i = 7; i >= 0; i--) {
        printf("%d", (b & (1 << i)) ? 1 : 0);
    }
    printf(" = ");
    for(int i = 7; i >= 0; i--) {
        printf("%d", ((a & b) & (1 << i)) ? 1 : 0);
    }
    printf(")\n");
}

// Function to perform and print bitwise OR operation
void bitwise_or(int a, int b) {
    printf("Bitwise OR of %d and %d is: %d (in binary: ", a, b, a | b);
    for(int i = 7; i >= 0; i--) {
        printf("%d", (a & (1 << i)) ? 1 : 0);
    }
    printf(" | ");
    for(int i = 7; i >= 0; i--) {
        printf("%d", (b & (1 << i)) ? 1 : 0);
    }
    printf(" = ");
    for(int i = 7; i >= 0; i--) {
        printf("%d", ((a | b) & (1 << i)) ? 1 : 0);
    }
    printf(")\n");
}

// Function to perform and print bitwise XOR operation
void bitwise_xor(int a, int b) {
    printf("Bitwise XOR of %d and %d is: %d (in binary: ", a, b, a ^ b);
    for(int i = 7; i >= 0; i--) {
        printf("%d", (a & (1 << i)) ? 1 : 0);
    }
    printf(" ^ ");
    for(int i = 7; i >= 0; i--) {
        printf("%d", (b & (1 << i)) ? 1 : 0);
    }
    printf(" = ");
    for(int i = 7; i >= 0; i--) {
        printf("%d", ((a ^ b) & (1 << i)) ? 1 : 0);
    }
    printf(")\n");
}

// Function to perform bitwise NOT operation
void bitwise_not(int a) {
    printf("Bitwise NOT of %d is: %d (in binary: ", a, ~a);
    for(int i = 7; i >= 0; i--) {
        printf("%d", (a & (1 << i)) ? 1 : 0);
    }
    printf(" ~ = ");
    for(int i = 7; i >= 0; i--) {
        printf("%d", ((~a) & (1 << i)) ? 1 : 0);
    }
    printf(")\n");
}

// Main function to orchestrate bitwise operations
int main() {
    srand(time(NULL)); // Seed for random number generation
    for (int i = 0; i < 5; i++) {
        int a = random_in_range(0, 255);
        int b = random_in_range(0, 255);
        
        printf("Operation %d\n", i + 1);
        bitwise_and(a, b);
        bitwise_or(a, b);
        bitwise_xor(a, b);
        bitwise_not(a);
        bitwise_not(b);
        printf("\n");
    }
    
    return 0; // Program successfully executed
}