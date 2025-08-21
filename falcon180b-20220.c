//Falcon-180B DATASET v1.0 Category: Recursive ; Style: ultraprecise
#include <stdio.h>

// A utility function to print a binary number
void printBin(int n)
{
    if (n == 0)
        return;
    printBin(n >> 1);
    printf("%d", n & 1);
}

// A recursive function to calculate factorial of a number
int factorial(int n)
{
    if (n == 0)
        return 1;
    return n * factorial(n - 1);
}

// A recursive function to calculate Fibonacci series up to n terms
void fibonacci(int n)
{
    int t1 = 0, t2 = 1, nextTerm;

    printf("Fibonacci series up to %d terms:\n", n);
    printf("0 1 ");

    for (int i = 2; i < n; i++)
    {
        nextTerm = t1 + t2;
        t1 = t2;
        t2 = nextTerm;
        printf("%d ", t1);
    }
}

// A recursive function to calculate sum of digits in a number
int sumOfDigits(int n)
{
    if (n == 0)
        return 0;
    return n % 10 + sumOfDigits(n / 10);
}

int main()
{
    // Test the recursive functions
    printf("Factorial of 5 is: %d\n", factorial(5));
    fibonacci(10);
    printf("Sum of digits in 12345 is: %d\n", sumOfDigits(12345));
    printBin(7);

    return 0;
}