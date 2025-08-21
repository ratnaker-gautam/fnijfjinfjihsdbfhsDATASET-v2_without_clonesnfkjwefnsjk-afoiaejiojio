//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FIB_MAX 46  // Maximum Fibonacci number to calculate

// Function to calculate the nth Fibonacci number
unsigned long long int fib(int n) {
    if (n <= 1)
        return n;
    return fib(n - 1) + fib(n - 2);
}

// Function to generate a random Fibonacci number
unsigned long long int rand_fib() {
    return fib(rand() % FIB_MAX);
}

// Function to visualize the Fibonacci sequence
void visualize_fib(unsigned long long int fib_num) {
   // Calculate the number of digits in the Fibonacci number
    int num_digits = 0;
    unsigned long long int temp = fib_num;
    while (temp > 0) {
        temp /= 10;
        num_digits++;
    }

    // Print the Fibonacci number
    printf("%llu: ", fib_num);

    // Print the corresponding number of stars
    for (int i = 0; i < num_digits; i++) {
        printf("*");
    }

    // Print a newline character
    printf("\n");
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate and visualize 100 random Fibonacci numbers
    for (int i = 0; i < 100; i++) {
        visualize_fib(rand_fib());
    }

    return 0;
}