//Falcon-180B DATASET v1.0 Category: Recursive ; Style: automated
#include <stdio.h>

// Helper function to print a string in reverse order
void reversePrint(char* str, int length) {
    if (length == 0) {
        return;
    }
    printf("%c", str[length - 1]);
    reversePrint(str, length - 1);
}

// Recursive function to print a string in reverse order
void printReverse(char* str) {
    int length = strlen(str);
    reversePrint(str, length);
    printf("\n");
}

// Recursive function to calculate the factorial of a number
int factorial(int n) {
    if (n == 0) {
        return 1;
    }
    return n * factorial(n - 1);
}

// Recursive function to calculate the nth Fibonacci number
int fibonacci(int n) {
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return 1;
    }
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Recursive function to calculate the sum of an array
int arraySum(int* arr, int size) {
    if (size == 0) {
        return 0;
    }
    return arr[size - 1] + arraySum(arr, size - 1);
}

int main() {
    // Test the printReverse function
    char str1[] = "Hello, world!";
    printReverse(str1);

    // Test the factorial function
    int n1 = 5;
    printf("Factorial of %d is: %d\n", n1, factorial(n1));

    // Test the fibonacci function
    int n2 = 7;
    printf("Fibonacci number at position %d is: %d\n", n2, fibonacci(n2));

    // Test the arraySum function
    int arr3[] = {1, 2, 3, 4, 5};
    int size3 = sizeof(arr3) / sizeof(arr3[0]);
    printf("Sum of elements in array: %d\n", arraySum(arr3, size3));

    return 0;
}