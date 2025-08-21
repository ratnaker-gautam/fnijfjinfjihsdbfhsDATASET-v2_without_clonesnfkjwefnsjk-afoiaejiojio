//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max (inclusive)
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the Fibonacci sequence up to n terms
void fibonacci(int n) {
    int t1 = 0, t2 = 1, nextTerm;

    printf("Fibonacci sequence up to %d terms:\n", n);
    printf("0 1 ");

    for (int i = 2; i < n; i++) {
        nextTerm = t1 + t2;
        t1 = t2;
        t2 = nextTerm;
        printf("%d ", nextTerm);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Example usage of rand_num function
    int randomNum = rand_num(1, 100);
    printf("Random number between 1 and 100: %d\n", randomNum);

    // Example usage of factorial function
    int num = 5;
    printf("Factorial of %d: %d\n", num, factorial(num));

    // Example usage of fibonacci function
    int numTerms = 10;
    fibonacci(numTerms);

    return 0;
}