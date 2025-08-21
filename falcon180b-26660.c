//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_DIGITS 1000

// Function to calculate the nth Fibonacci number
long long fibonacci(int n) {
    long long fib[2] = {0, 1};
    long long result = 0;

    for (int i = 2; i <= n; i++) {
        result = fib[0] + fib[1];
        fib[0] = fib[1];
        fib[1] = result;
    }

    return result;
}

// Function to print the Fibonacci sequence up to n numbers
void print_fibonacci(int n) {
    long long num = fibonacci(n);
    int digits = 0;

    // Count the number of digits in the Fibonacci number
    while (num > 0) {
        num /= 10;
        digits++;
    }

    // Print the Fibonacci number with leading zeros
    printf("Fibonacci number %d has %d digits:\n", n, digits);
    for (int i = 0; i < digits; i++) {
        printf("0");
    }
    printf("%lld\n", num);
}

int main() {
    srand(time(NULL));

    // Prompt the user for the number of Fibonacci numbers to print
    int num_fibonacci_numbers = rand() % MAX_NUMBERS + 1;

    printf("Welcome to the Fibonacci Sequence Visualizer!\n");
    printf("In the year of our Lord %d, we shall display %d Fibonacci numbers.\n", 1500 + rand() % 100, num_fibonacci_numbers);
    printf("The first %d numbers in the Fibonacci sequence are:\n", num_fibonacci_numbers);

    // Print the first n Fibonacci numbers
    for (int i = 0; i < num_fibonacci_numbers; i++) {
        print_fibonacci(i);
    }

    return 0;
}