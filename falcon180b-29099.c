//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Sherlock Holmes
#include <stdio.h>

// Function to print a string in reverse order
void reverseString(char str[]) {
    int len = strlen(str);
    for (int i = len - 1; i >= 0; i--) {
        printf("%c", str[i]);
    }
}

// Recursive function to calculate factorial of a number
int factorial(int n) {
    if (n == 0)
        return 1;
    else
        return n * factorial(n - 1);
}

// Function to calculate GCD using Euclid's algorithm
int gcd(int a, int b) {
    if (b == 0)
        return a;
    else
        return gcd(b, a % b);
}

// Recursive function to calculate Fibonacci series up to n terms
void fibonacci(int n) {
    int t1 = 0, t2 = 1, nextTerm;

    for (int i = 1; i <= n; ++i) {
        printf("%d ", t1);
        nextTerm = t1 + t2;
        t1 = t2;
        t2 = nextTerm;
    }
}

// Main function
int main() {
    // Test reverseString function
    char str[] = "Elementary, my dear Watson!";
    printf("Original string: %s\n", str);
    reverseString(str);
    printf("\nReversed string: %s\n", str);

    // Test factorial function
    int num = 5;
    printf("\nFactorial of %d = %d\n", num, factorial(num));

    // Test gcd function
    int a = 24, b = 36;
    printf("\nGCD of %d and %d = %d\n", a, b, gcd(a, b));

    // Test fibonacci function
    int n = 10;
    printf("\nFibonacci series up to %d terms:\n", n);
    fibonacci(n);

    return 0;
}