//Falcon2-11B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Function to generate Fibonacci numbers
int fibonacci(int n) {
    if (n <= 1) {
        return n;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main() {
    // Generate Fibonacci numbers up to a given limit
    int limit = 20;
    int i;
    for (i = 0; i < limit; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");

    // Display the Fibonacci sequence
    printf("Fibonacci Sequence: ");
    for (i = 0; i < limit; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");

    // Draw a line to separate the numbers from the sequence
    printf("========================\n");

    // Generate the Fibonacci sequence using a while loop
    int j;
    int num1 = 0;
    int num2 = 1;
    int num3 = 0;
    int num4 = 1;
    int num5 = 0;
    int num6 = 1;
    for (j = 0; j < limit; j++) {
        printf("%d ", num1);
        num1 = num2;
        num2 = num3;
        num3 = num4;
        num4 = num5;
        num5 = num6;
        num6 = num1 + num2;
    }
    printf("\n");

    // Draw a line to separate the sequence from the numbers
    printf("========================\n");

    // Generate the Fibonacci sequence using a do-while loop
    int k;
    int num7 = 0;
    int num8 = 1;
    do {
        printf("%d ", num7);
        num7 = num8;
        num8 = num7 + num8;
    } while (num8 < limit);
    printf("\n");

    return 0;
}