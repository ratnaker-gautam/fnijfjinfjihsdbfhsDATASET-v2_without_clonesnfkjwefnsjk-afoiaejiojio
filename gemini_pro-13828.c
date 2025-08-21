//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: configurable
#include <stdio.h>

// Define the function to calculate the factorial of a number
int factorial(int n) {
    // Base case: factorial of 0 is 1
    if (n == 0) {
        return 1;
    }

    // Recursive case: factorial of n is n multiplied by the factorial of n-1
    return n * factorial(n - 1);
}

// Define the function to calculate the Fibonacci sequence
int fibonacci(int n) {
    // Base cases: fibonacci of 0 is 0, fibonacci of 1 is 1
    if (n == 0) {
        return 0;
    } else if (n == 1) {
        return 1;
    }

    // Recursive case: fibonacci of n is the sum of the fibonacci of n-1 and n-2
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Define the function to calculate the power of a number
int power(int base, int exponent) {
    // Base case: power of 0 is 1
    if (exponent == 0) {
        return 1;
    }

    // Recursive case: power of n is the base multiplied by the power of n-1
    return base * power(base, exponent - 1);
}

// Define the function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
    // Base case: gcd of a number and 0 is the number itself
    if (b == 0) {
        return a;
    }

    // Recursive case: gcd of a and b is the gcd of b and the remainder of a divided by b
    return gcd(b, a % b);
}

// Define the function to calculate the least common multiple of two numbers
int lcm(int a, int b) {
    // lcm of a and b is the product of a and b divided by their gcd
    return (a * b) / gcd(a, b);
}

// Define the function to calculate the sum of the digits of a number
int sum_digits(int n) {
    // Base case: sum of digits of 0 is 0
    if (n == 0) {
        return 0;
    }

    // Recursive case: sum of digits of n is the last digit of n plus the sum of digits of n divided by 10
    return n % 10 + sum_digits(n / 10);
}

// Define the function to reverse a string
char *reverse_string(char *str) {
    // Base case: if the string is empty, return the string
    if (*str == '\0') {
        return str;
    }

    // Recursive case: reverse the string by swapping the first and last characters and reversing the substring between the first and last characters
    char temp = *str;
    *str = *(str + strlen(str) - 1);
    *(str + strlen(str) - 1) = temp;
    reverse_string(str + 1);

    return str;
}

// Define the main function
int main() {
    // Print the factorial of 5
    printf("Factorial of 5: %d\n", factorial(5));

    // Print the Fibonacci sequence up to 10
    printf("Fibonacci sequence up to 10: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");

    // Print the power of 2 to the power of 10
    printf("Power of 2 to the power of 10: %d\n", power(2, 10));

    // Print the greatest common divisor of 12 and 18
    printf("Greatest common divisor of 12 and 18: %d\n", gcd(12, 18));

    // Print the least common multiple of 12 and 18
    printf("Least common multiple of 12 and 18: %d\n", lcm(12, 18));

    // Print the sum of the digits of 12345
    printf("Sum of the digits of 12345: %d\n", sum_digits(12345));

    // Print the reversed string of "Hello"
    char str[] = "Hello";
    printf("Reversed string of \"Hello\": %s\n", reverse_string(str));

    return 0;
}