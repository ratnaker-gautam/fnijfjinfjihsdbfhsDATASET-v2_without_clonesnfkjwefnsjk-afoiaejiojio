//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

void printArray(int* arr, int size);
int factorial(int n);
int fibonacci(int n);
void hanoi(int n, char source, char destination, char auxiliary);
int sumOfDigits(int n);
void reverseString(char* str, int start, int end);

// Function to print an array
void printArray(int* arr, int size) {
    if (size <= 0) {
        return;
    }
    printf("%d ", arr[0]);
    printArray(arr + 1, size - 1);
}

// Function to calculate factorial
int factorial(int n) {
    if (n < 0) {
        printf("Factorial of a negative number doesn't exist.\n");
        return -1;
    }
    if (n == 0 || n == 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

// Function to calculate Fibonacci sequence
int fibonacci(int n) {
    if (n < 0) {
        printf("Fibonacci of a negative number doesn't exist.\n");
        return -1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Function to implement Tower of Hanoi
void hanoi(int n, char source, char destination, char auxiliary) {
    if (n == 1) {
        printf("Move disk 1 from %c to %c\n", source, destination);
        return;
    }
    hanoi(n - 1, source, auxiliary, destination);
    printf("Move disk %d from %c to %c\n", n, source, destination);
    hanoi(n - 1, auxiliary, destination, source);
}

// Function to sum the digits of a number
int sumOfDigits(int n) {
    if (n < 0) n = -n;  // Handle negative numbers
    if (n == 0) {
        return 0;
    }
    return (n % 10) + sumOfDigits(n / 10);
}

// Function to reverse a string using recursion
void reverseString(char* str, int start, int end) {
    if (start >= end) {
        return;
    }
    char temp = str[start];
    str[start] = str[end];
    str[end] = temp;
    reverseString(str, start + 1, end - 1);
}

// Main function to demonstrate the usage of recursive functions
int main() {
    printf("Factorial of 5: %d\n", factorial(5));
    printf("Fibonacci of 10: %d\n", fibonacci(10));

    printf("Tower of Hanoi Steps (3 disks):\n");
    hanoi(3, 'A', 'C', 'B');

    int num = 12345;
    printf("Sum of digits in %d: %d\n", num, sumOfDigits(num));

    char str[] = "Hello, World!";
    printf("Original string: %s\n", str);
    reverseString(str, 0, sizeof(str) - 2);  // Exclude the null terminator
    printf("Reversed string: %s\n", str);

    int arr[] = {1, 2, 3, 4, 5};
    printf("Array elements: ");
    printArray(arr, sizeof(arr) / sizeof(arr[0]));
    printf("\n");

    return 0;
}