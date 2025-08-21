//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a function to generate a random number between 1 and 10
int randomNumber(void) {
    return (rand() % 10) + 1;
}

// Define a function to calculate the factorial of a given number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Define a function to calculate the sum of the first n natural numbers
int sumNaturalNumbers(int n) {
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    return sum;
}

// Define a function to calculate the product of two given numbers
int product(int a, int b) {
    return a * b;
}

// Define a function to calculate the difference between two given numbers
int difference(int a, int b) {
    return a - b;
}

// Define a function to calculate the absolute value of a given number
int absoluteValue(int n) {
    return abs(n);
}

int main() {
    srand(time(NULL)); // seed the random number generator

    // Exercise 1: Calculate the factorial of a random number
    int n = randomNumber();
    printf("The factorial of %d is %d\n", n, factorial(n));

    // Exercise 2: Calculate the sum of the first n natural numbers
    int n2 = randomNumber();
    printf("The sum of the first %d natural numbers is %d\n", n2, sumNaturalNumbers(n2));

    // Exercise 3: Calculate the product of two random numbers
    int a = randomNumber();
    int b = randomNumber();
    printf("The product of %d and %d is %d\n", a, b, product(a, b));

    // Exercise 4: Calculate the difference between two random numbers
    a = randomNumber();
    b = randomNumber();
    printf("The difference between %d and %d is %d\n", a, b, difference(a, b));

    // Exercise 5: Calculate the absolute value of a random number
    int n3 = randomNumber();
    printf("The absolute value of %d is %d\n", n3, absoluteValue(n3));

    return 0;
}