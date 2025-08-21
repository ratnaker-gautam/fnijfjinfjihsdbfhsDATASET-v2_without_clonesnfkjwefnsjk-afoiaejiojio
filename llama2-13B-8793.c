//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 10
int get_random_number() {
    return (rand() % 10) + 1;
}

// Function to calculate the factorial of a given number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the sum of the first n natural numbers
int sum_of_natural_numbers(int n) {
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    return sum;
}

// Function to calculate the product of the first n natural numbers
int product_of_natural_numbers(int n) {
    int product = 1;
    for (int i = 1; i <= n; i++) {
        product *= i;
    }
    return product;
}

int main() {
    srand(time(NULL)); // seed the random number generator

    // Exercise 1: Calculate the factorial of a random number
    int n = get_random_number();
    printf("The factorial of %d is %d\n", n, factorial(n));

    // Exercise 2: Calculate the sum of the first n natural numbers
    n = get_random_number();
    printf("The sum of the first %d natural numbers is %d\n", n, sum_of_natural_numbers(n));

    // Exercise 3: Calculate the product of the first n natural numbers
    n = get_random_number();
    printf("The product of the first %d natural numbers is %d\n", n, product_of_natural_numbers(n));

    return 0;
}