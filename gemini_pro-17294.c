//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: automated
#include <stdio.h>

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Function to calculate the sum of the digits of a number
int sumOfDigits(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n % 10 + sumOfDigits(n / 10);
    }
}

// Function to calculate the reverse of a number
int reverse(int n) {
    if (n == 0) {
        return 0;
    } else {
        return (n % 10) * 10 + reverse(n / 10);
    }
}

// Function to check if a number is a palindrome
int isPalindrome(int n) {
    if (n == reverse(n)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Function to calculate the least common multiple of two numbers
int lcm(int a, int b) {
    return (a * b) / gcd(a, b);
}

// Function to calculate the Fibonacci sequence
int fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Function to calculate the number of ways to climb a staircase of n steps
int countWaysToClimb(int n) {
    if (n == 0) {
        return 1;
    } else if (n == 1) {
        return 1;
    } else if (n == 2) {
        return 2;
    } else {
        return countWaysToClimb(n - 1) + countWaysToClimb(n - 2) + countWaysToClimb(n - 3);
    }
}

// Function to calculate the number of ways to partition a set of n elements
int countPartitions(int n) {
    if (n == 0) {
        return 1;
    } else {
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            sum += countPartitions(n - i);
        }
        return sum;
    }
}

// Function to calculate the number of ways to arrange n objects in a line
int countArrangements(int n) {
    if (n == 0) {
        return 1;
    } else {
        int sum = 0;
        for (int i = 1; i <= n; i++) {
            sum += countArrangements(n - i) * i;
        }
        return sum;
    }
}

// Function to calculate the number of ways to select r objects from a set of n objects
int countCombinations(int n, int r) {
    if (r == 0 || r == n) {
        return 1;
    } else {
        return countCombinations(n - 1, r - 1) + countCombinations(n - 1, r);
    }
}

// Function to calculate the number of ways to select r objects from a set of n objects without replacement
int countPermutations(int n, int r) {
    if (r == 0) {
        return 1;
    } else {
        return n * countPermutations(n - 1, r - 1);
    }
}

int main() {
    printf("Factorial of 5: %d\n", factorial(5));
    printf("Sum of digits of 1234: %d\n", sumOfDigits(1234));
    printf("Reverse of 1234: %d\n", reverse(1234));
    printf("Is 12321 a palindrome? %d\n", isPalindrome(12321));
    printf("GCD of 12 and 18: %d\n", gcd(12, 18));
    printf("LCM of 12 and 18: %d\n", lcm(12, 18));
    printf("Fibonacci sequence: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\nNumber of ways to climb a staircase of 5 steps: %d\n", countWaysToClimb(5));
    printf("Number of ways to partition a set of 5 elements: %d\n", countPartitions(5));
    printf("Number of ways to arrange 5 objects in a line: %d\n", countArrangements(5));
    printf("Number of ways to select 2 objects from a set of 5 objects: %d\n", countCombinations(5, 2));
    printf("Number of ways to select 2 objects from a set of 5 objects without replacement: %d\n", countPermutations(5, 2));
    return 0;
}