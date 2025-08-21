//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function declarations
void optimizeBootSequence(int *sequence, int size);
void displaySequence(int *sequence, int size);
void swap(int *a, int *b);
void generateRandomSequence(int *sequence, int size);
int isPrime(int n);

int main() {
    // Seed for random number generation
    srand(time(NULL));
    
    const int SIZE = 10; // Size of the boot items
    int bootSequence[SIZE];
    
    // Generate a random boot sequence
    generateRandomSequence(bootSequence, SIZE);
    
    printf("Initial Boot Sequence:\n");
    displaySequence(bootSequence, SIZE);
    
    // Optimize the boot sequence
    optimizeBootSequence(bootSequence, SIZE);
    
    printf("\nOptimized Boot Sequence:\n");
    displaySequence(bootSequence, SIZE);
    
    return 0;
}

// Function to optimize the boot sequence using a basic prime-first strategy
void optimizeBootSequence(int *sequence, int size) {
    int i, j;
    
    // Traverse the sequence to place primes at the beginning
    for (i = 0; i < size; i++) {
        if (isPrime(sequence[i])) {
            for (j = i; j > 0 && !isPrime(sequence[j - 1]); j--) {
                swap(&sequence[j], &sequence[j - 1]);
            }
        }
    }
}

// Function to display the sequence
void displaySequence(int *sequence, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", sequence[i]);
    }
    printf("\n");
}

// Function to swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to generate a random sequence of integers
void generateRandomSequence(int *sequence, int size) {
    for (int i = 0; i < size; i++) {
        sequence[i] = rand() % 100; // Random integers between 0 and 99
    }
}

// Function to check if a number is prime
int isPrime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i*i <= n; i++) {
        if (n % i == 0) return 0;
    }
    return 1;
}