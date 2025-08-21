//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 11

// ASCII art title and intro
void intro() {
    printf("\n");
    printf("-------------------------------------------------------\n");
    printf("|                     Fibonacci                       |\n");
    printf("|                     Sequence                        |\n");
    printf("|                 Visualizer                         |\n");
    printf("|                                                     |\n");
    printf("-------------------------------------------------------|\n");
    printf("|\n");
}

// Function to print the Fibonacci sequence
void print_fibonacci(int n) {
    if (n <= 0) {
        return;
    }

    int fib1 = 0, fib2 = 1;

    if (n == 1) {
        printf("%d\n", fib1);
        return;
    }

    int i;
    for (i = 0; i < n - 1; i++) {
        int fib_next = fib1 + fib2;
        printf("%d ", fib1);
        fib1 = fib2;
        fib2 = fib_next;
    }

    printf("%d\n", fib2);
}

// Fibonacci sequence generation using recursion
int fib(int n) {
    if (n <= 1) {
        return n;
    }

    return fib(n - 1) + fib(n - 2);
}

int main() {
    srand(time(NULL));
    int sequence_length = 10 + (rand() % 10);

    intro();
    printf("Generating Fibonacci sequence of length %d...\n", sequence_length);

    // Print the Fibonacci sequence using the recursive function
    print_fibonacci(sequence_length);

    printf("Using the iterative function, the same sequence would be:\n");
    int fib1 = 0, fib2 = 1;

    printf("%d ", fib1);
    fib2 = fib1 + fib2;

    for (int i = 2; i < sequence_length; i++) {
        printf("%d ", fib2);
        fib1 = fib2 - fib1;
        fib2 += fib1;
    }

    printf("\n");
    return 0;
}