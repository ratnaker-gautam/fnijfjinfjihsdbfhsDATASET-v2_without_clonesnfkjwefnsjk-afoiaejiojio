//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// A recursive function to calculate the factorial of a number
int factorial(int n)
{
    if (n == 0)    // Base case
        return 1;
    else            // Recursive case
        return n * factorial(n - 1);
}

// A recursive function to calculate the nth Fibonacci number
int fibonacci(int n)
{
    if (n == 0 || n == 1)    // Base cases
        return 1;
    else            // Recursive case
        return fibonacci(n - 1) + fibonacci(n - 2);
}

// A recursive function to calculate the sum of the digits of a number
int sumOfDigits(int n)
{
    if (n == 0)    // Base case
        return 0;
    else            // Recursive case
        return n % 10 + sumOfDigits(n / 10);
}

// A recursive function to calculate the reverse of a number
int reverse(int n)
{
    if (n == 0)    // Base case
        return 0;
    else            // Recursive case
        return (n % 10) * (int)pow(10, floor(log10(n))) + reverse(n / 10);
}

// A recursive function to check if a number is prime
int isPrime(int n)
{
    if (n <= 1)    // Base cases
        return 0;
    else if (n <= 3)
        return 1;
    else if (n % 2 == 0 || n % 3 == 0)
        return 0;
    else            // Recursive case
        return isPrime(n - 1);
}

// A recursive function to calculate the greatest common divisor of two numbers
int gcd(int a, int b)
{
    if (b == 0)    // Base case
        return a;
    else            // Recursive case
        return gcd(b, a % b);
}

// A recursive function to calculate the least common multiple of two numbers
int lcm(int a, int b)
{
    return (a * b) / gcd(a, b);
}

// A recursive function to calculate the nth term of the geometric progression
int geometricProgression(int a, int r, int n)
{
    if (n == 0)    // Base case
        return a;
    else            // Recursive case
        return a * (int)pow(r, n - 1);
}

// A recursive function to calculate the nth term of the arithmetic progression
int arithmeticProgression(int a, int d, int n)
{
    if (n == 0)    // Base case
        return a;
    else            // Recursive case
        return a + (n - 1) * d;
}

// A recursive function to calculate the nth term of the binomial expansion of (a + b)^n
int binomialExpansion(int a, int b, int n)
{
    if (n == 0)    // Base case
        return 1;
    else            // Recursive case
        return (a * binomialExpansion(a, b, n - 1)) + (b * binomialExpansion(a, b, n - 2));
}

int main()
{
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);
    printf("The factorial of %d is %d.\n", n, factorial(n));
    printf("The %dth Fibonacci number is %d.\n", n, fibonacci(n));
    printf("The sum of the digits of %d is %d.\n", n, sumOfDigits(n));
    printf("The reverse of %d is %d.\n", n, reverse(n));
    printf("%d is %s.\n", n, isPrime(n) ? "prime" : "not prime");
    printf("The greatest common divisor of %d and %d is %d.\n", n, n + 1, gcd(n, n + 1));
    printf("The least common multiple of %d and %d is %d.\n", n, n + 1, lcm(n, n + 1));
    printf("The %dth term of the geometric progression with a = %d, r = %d is %d.\n", n, n + 1, n + 2, geometricProgression(n + 1, n + 2, n));
    printf("The %dth term of the arithmetic progression with a = %d, d = %d is %d.\n", n, n + 1, n + 2, arithmeticProgression(n + 1, n + 2, n));
    printf("The %dth term of the binomial expansion of (%d + %d)^%d is %d.\n", n, n + 1, n + 2, n, binomialExpansion(n + 1, n + 2, n));
    return 0;
}