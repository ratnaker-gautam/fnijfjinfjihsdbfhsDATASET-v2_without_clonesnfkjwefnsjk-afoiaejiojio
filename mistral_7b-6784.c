//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DIGITS 100

// Function to check if a character is a digit
int is_digit(char c) {
    return (isdigit(c) || c == '0' || c == '1');
}

// Function to print a single digit character
void print_digit(char digit) {
    putchar(digit + '0');
}

// Function to print a Fibonacci number as a string
void print_fib(unsigned long long n) {
    unsigned char fib[MAX_DIGITS];
    unsigned long long prev = 0, current = 1;

    // Generate digits of Fibonacci number
    while (n > 0) {
        fib[sizeof(fib) - 1 - (n % 2)] = '0' + current % 10;
        unsigned long long tmp = prev + current;
        prev = current;
        current = tmp;
        n /= 2;
    }

    // Print digits in reverse order
    for (size_t i = 0; i < sizeof(fib); i++) {
        putchar('0' + fib[i]);
    }
    putchar('\n');
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <number_of_digits>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    unsigned long long digits = strtoull(argv[1], NULL, 0);

    if (digits < 0 || (digits > 0 && (digits % 2) != 0)) {
        fprintf(stderr, "Error: Invalid number of digits.\n");
        fprintf(stderr, "Number of digits must be non-negative and even.\n");
        exit(EXIT_FAILURE);
    }

    putchar('Fibonacci sequence of length ');
    print_digit(digits / 2);
    putchar(':\n');

    print_digit('0');
    print_digit('1');

    unsigned long long prev = 0, current = 1;

    for (size_t i = 0; i < digits / 2; i++) {
        print_fib(prev + current);
        unsigned long long tmp = prev + current;
        prev = current;
        current = tmp;
    }

    return EXIT_SUCCESS;
}