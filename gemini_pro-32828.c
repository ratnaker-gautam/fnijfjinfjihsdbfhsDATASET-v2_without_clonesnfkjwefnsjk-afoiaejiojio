//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: cheerful
#include <stdio.h>

// Declare a function to calculate the factorial of a number
int factorial(int n) {
    // Base case: factorial of 0 is 1
    if (n == 0) {
        return 1;
    }
    // Recursive case: calculate the factorial of n by multiplying n with the factorial of (n-1)
    else {
        return n * factorial(n - 1);
    }
}

// Declare a function to count the number of digits in a number
int countDigits(int n) {
    // Base case: if n is 0, it has 0 digits
    if (n == 0) {
        return 0;
    }
    // Recursive case: count the number of digits in n by adding 1 to the count of digits in (n/10)
    else {
        return 1 + countDigits(n / 10);
    }
}

// Declare a function to check if a number is a palindrome
int isPalindrome(int n) {
    // Base case: single-digit numbers are palindromes
    if (n < 10) {
        return 1;
    }
    // Recursive case: check if the first and last digits of n are the same
    else if (n % 10 == n / (int)pow(10, countDigits(n) - 1)) {
        // Remove the first and last digits and check if the remaining number is a palindrome
        return isPalindrome((n % (int)pow(10, countDigits(n) - 1)) / 10);
    }
    // Otherwise, n is not a palindrome
    else {
        return 0;
    }
}

// Declare a function to find the greatest common divisor (GCD) of two numbers using Euclid's algorithm
int gcd(int a, int b) {
    // Base case: if b is 0, then the GCD is a
    if (b == 0) {
        return a;
    }
    // Recursive case: calculate the GCD of b and the remainder of a divided by b
    else {
        return gcd(b, a % b);
    }
}

// Declare a function to calculate the Fibonacci sequence using recursion
int fibonacci(int n) {
    // Base cases: Fibonacci of 0 is 0, Fibonacci of 1 is 1
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    }
    // Recursive case: calculate the Fibonacci of n by adding the Fibonacci of (n-1) and (n-2)
    else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

int main() {
    // Declare a variable to store the user's input
    int n;

    // Prompt the user to enter a number
    printf("Enter a number: ");
    scanf("%d", &n);

    // Calculate the factorial of the number
    int factorialResult = factorial(n);

    // Count the number of digits in the number
    int numDigits = countDigits(n);

    // Check if the number is a palindrome
    int isPalindromeResult = isPalindrome(n);

    // Find the greatest common divisor of n and 10
    int gcdResult = gcd(n, 10);

    // Calculate the Fibonacci of n
    int fibonacciResult = fibonacci(n);

    // Print the results
    printf("Factorial of %d: %d\n", n, factorialResult);
    printf("Number of digits in %d: %d\n", n, numDigits);
    printf("Is %d a palindrome? %s\n", n, isPalindromeResult ? "Yes" : "No");
    printf("GCD of %d and 10: %d\n", n, gcdResult);
    printf("Fibonacci of %d: %d\n", n, fibonacciResult);

    return 0;
}