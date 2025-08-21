//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

// Define the factorial function recursively
int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

// Define the Fibonacci function recursively
int fibonacci(int n) {
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2);
    }
}

// Define the greatest common divisor function recursively
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Define the least common multiple function recursively
int lcm(int a, int b) {
    return a * b / gcd(a, b);
}

// Define the power function recursively
int power(int base, int exponent) {
    if (exponent == 0) {
        return 1;
    } else {
        return base * power(base, exponent - 1);
    }
}

// Define the sum of digits function recursively
int sum_of_digits(int n) {
    if (n == 0) {
        return 0;
    } else {
        return n % 10 + sum_of_digits(n / 10);
    }
}

// Define the reverse a number function recursively
int reverse_number(int n) {
    if (n == 0) {
        return 0;
    } else {
        return (n % 10) * 10 + reverse_number(n / 10);
    }
}

// Define the check if a number is prime function recursively
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    } else if (n <= 3) {
        return 1;
    } else if (n % 2 == 0 || n % 3 == 0) {
        return 0;
    } else {
        int i = 5;
        while (i * i <= n) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return 0;
            }
            i += 6;
        }
        return 1;
    }
}

// Define the find the nth prime number function recursively
int find_nth_prime(int n) {
    int i = 1;
    int count = 0;
    while (count < n) {
        i++;
        if (is_prime(i)) {
            count++;
        }
    }
    return i;
}

int main() {
    // Print the factorial of a number
    printf("The factorial of 5 is %d\n", factorial(5));

    // Print the Fibonacci sequence of a number
    printf("The Fibonacci sequence of 10 is: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");

    // Print the greatest common divisor of two numbers
    printf("The greatest common divisor of 12 and 18 is %d\n", gcd(12, 18));

    // Print the least common multiple of two numbers
    printf("The least common multiple of 12 and 18 is %d\n", lcm(12, 18));

    // Print the power of a number
    printf("The power of 2 raised to the power of 10 is %d\n", power(2, 10));

    // Print the sum of digits of a number
    printf("The sum of digits of 12345 is %d\n", sum_of_digits(12345));

    // Print the reverse of a number
    printf("The reverse of 12345 is %d\n", reverse_number(12345));

    // Print if a number is prime
    printf("Is 17 prime? %d\n", is_prime(17));

    // Print the nth prime number
    printf("The 10th prime number is %d\n", find_nth_prime(10));

    return 0;
}