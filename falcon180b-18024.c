//Falcon-180B DATASET v1.0 Category: Recursive ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

// Function to print an array in reverse order
void printReverse(int arr[], int size) {
    if (size == 0)
        return;
    printReverse(arr, size - 1);
    printf("%d ", arr[size - 1]);
}

// Recursive function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0)
        return 1;
    else
        return n * factorial(n - 1);
}

// Recursive function to calculate the Fibonacci sequence
int fibonacci(int n) {
    if (n <= 1)
        return n;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}

// Recursive function to calculate the sum of digits in a number
int sumOfDigits(int n) {
    if (n == 0)
        return 0;
    else
        return n % 10 + sumOfDigits(n / 10);
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int size = sizeof(arr) / sizeof(arr[0]);
    printf("Array in reverse order: ");
    printReverse(arr, size);
    printf("\n");

    int num = 5;
    printf("Factorial of %d: %d\n", num, factorial(num));

    int fibNum = 7;
    printf("Fibonacci of %d: %d\n", fibNum, fibonacci(fibNum));

    int num2 = 12345;
    printf("Sum of digits of %d: %d\n", num2, sumOfDigits(num2));

    return 0;
}