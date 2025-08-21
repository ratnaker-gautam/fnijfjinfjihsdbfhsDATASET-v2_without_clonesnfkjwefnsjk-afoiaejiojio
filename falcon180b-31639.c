//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

// Function to print an array in reverse order
void printArrayReverse(int arr[], int size) {
    if (size == 0)
        return;
    printf("%d ", arr[size - 1]);
    printArrayReverse(arr, size - 1);
}

// Recursive function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0)
        return 1;
    else
        return n * factorial(n - 1);
}

// Recursive function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n == 0)
        return 0;
    else if (n == 1)
        return 1;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

// Recursive function to calculate the sum of digits of a number
int sumOfDigits(int n) {
    if (n == 0)
        return 0;
    else
        return n % 10 + sumOfDigits(n / 10);
}

// Recursive function to reverse a string
char* reverseString(char* str, int start, int end) {
    char temp;
    if (start >= end)
        return str;
    temp = *(str + start);
    *(str + start) = *(str + end);
    *(str + end) = temp;
    return reverseString(str, start + 1, end - 1);
}

// Recursive function to check if a number is prime
int isPrime(int n) {
    if (n == 1)
        return 0;
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0)
            return 0;
    }
    return 1;
}

// Main function
int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Array in reverse order: ");
    printArrayReverse(arr, size);
    printf("\n");

    int n = 5;
    printf("Factorial of %d = %d\n", n, factorial(n));

    int m = 7;
    printf("Fibonacci number at position %d = %d\n", m, fibonacci(m));

    int num = 12345;
    printf("Sum of digits of %d = %d\n", num, sumOfDigits(num));

    char str[] = "Hello World";
    printf("Reverse of string: %s\n", reverseString(str, 0, strlen(str) - 1));

    int p = 7;
    if (isPrime(p))
        printf("%d is a prime number.\n", p);
    else
        printf("%d is not a prime number.\n", p);

    return 0;
}