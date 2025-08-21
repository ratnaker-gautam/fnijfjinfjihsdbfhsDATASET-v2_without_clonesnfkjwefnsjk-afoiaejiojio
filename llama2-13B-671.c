//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

// Function to calculate the factorial of a given number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the Fibonacci sequence of a given number
int fibonacci(int n) {
    if (n == 0 || n == 1) {
        return n;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to calculate the Collatz sequence of a given number
int collatz(int n) {
    if (n == 1) {
        return n;
    } else {
        return 3 * n + 1;
    }
}

int main() {
    srand(time(NULL));

    // Generate a random number between 1 and 100
    int random_number = (rand() % 100) + 1;

    // Calculate the factorial of the random number
    int factorial_result = factorial(random_number);

    // Calculate the Fibonacci sequence of the random number
    int fibonacci_result = fibonacci(random_number);

    // Calculate the Collatz sequence of the random number
    int collatz_result = collatz(random_number);

    // Print the results
    printf("Factorial of %d is %d\n", random_number, factorial_result);
    printf("Fibonacci sequence of %d is %d\n", random_number, fibonacci_result);
    printf("Collatz sequence of %d is %d\n", random_number, collatz_result);

    return 0;
}