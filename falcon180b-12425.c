//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

// Define a function to calculate the factorial of a given number
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Define a function to calculate the permutation of n objects taken r at a time
int permutation(int n, int r) {
    return factorial(n) / (factorial(n - r));
}

// Define a function to calculate the combination of n objects taken r at a time
int combination(int n, int r) {
    return permutation(n, r) * r;
}

// Define a function to calculate the Fibonacci sequence up to a given number of terms
void fibonacci(int n) {
    int a = 0, b = 1, c;
    printf("Fibonacci sequence up to %d terms:\n", n);
    printf("0 ");
    for (int i = 1; i < n; i++) {
        c = a + b;
        a = b;
        b = c;
        printf("%d ", c);
    }
}

int main() {
    // Test the factorial function
    printf("Factorial of 5 is: %d\n", factorial(5));

    // Test the permutation function
    printf("Permutation of 5 objects taken 3 at a time is: %d\n", permutation(5, 3));

    // Test the combination function
    printf("Combination of 5 objects taken 3 at a time is: %d\n", combination(5, 3));

    // Test the Fibonacci sequence function
    fibonacci(10);

    return 0;
}