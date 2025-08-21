//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Generate a random number between 1 and 10
int random_num() {
    return (rand() % 10) + 1;
}

// Calculate the factorial of a given number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Calculate the sum of the digits of a given number
int sum_digits(int n) {
    int sum = 0;
    while (n != 0) {
        sum += (n % 10);
        n /= 10;
    }
    return sum;
}

// Calculate the product of two given numbers
int product(int a, int b) {
    return a * b;
}

// Calculate the average of two given numbers
float average(int a, int b) {
    return (a + b) / 2.0;
}

// Generate a random number between 1 and 10, and print it
void print_random() {
    int num = random_num();
    printf("Random number: %d\n", num);
}

// Calculate the factorial of a given number, and print it
void print_factorial(int n) {
    int result = factorial(n);
    printf("Factorial of %d: %d\n", n, result);
}

// Calculate the sum of the digits of a given number, and print it
void print_sum_digits(int n) {
    int result = sum_digits(n);
    printf("Sum of digits of %d: %d\n", n, result);
}

// Calculate the product of two given numbers, and print it
void print_product(int a, int b) {
    int result = product(a, b);
    printf("Product of %d and %d: %d\n", a, b, result);
}

// Calculate the average of two given numbers, and print it
void print_average(int a, int b) {
    float result = average(a, b);
    printf("Average of %d and %d: %f\n", a, b, result);
}

int main() {
    // Generate a random number between 1 and 10, and print it
    print_random();

    // Calculate the factorial of 5, and print it
    print_factorial(5);

    // Calculate the sum of the digits of 123, and print it
    print_sum_digits(123);

    // Calculate the product of 2 and 3, and print it
    print_product(2, 3);

    // Calculate the average of 2 and 3, and print it
    print_average(2, 3);

    return 0;
}