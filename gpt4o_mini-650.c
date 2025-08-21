//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Function to perform addition
int add(int a, int b) {
    return a + b;
}

// Function to perform subtraction
int subtract(int a, int b) {
    return a - b;
}

// Function to perform multiplication
int multiply(int a, int b) {
    return a * b;
}

// Function to perform division
float divide(int a, int b) {
    if (b == 0) {
        printf("Error: Division by zero.\n");
        return 0.0;
    }
    return (float)a / b;
}

// Function to populate an array with random numbers
void populateArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random number between 0 and 99
    }
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to find the maximum value in an array
int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Function to find the minimum value in an array
int findMin(int arr[], int size) {
    int min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Function to calculate the average of an array
float calculateAverage(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return (float)sum / size;
}

// Function to calculate the sum of all elements
int sumArray(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Function to calculate the factorial of a number
int factorial(int n) {
    if (n < 0) return -1; // Undefined for negative numbers
    if (n == 0) return 1; // 0! is 1
    int result = 1;
    for (int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Main function
int main() {
    srand(time(0)); // Seed for randomness
    int numbers[SIZE];
    
    printf("Populating array with random numbers...\n");
    populateArray(numbers, SIZE);
    
    printf("Generated Array: ");
    printArray(numbers, SIZE);
    
    printf("Performing basic arithmetic operations:\n");
    int a = 10, b = 20;
    printf("Addition: %d + %d = %d\n", a, b, add(a, b));
    printf("Subtraction: %d - %d = %d\n", a, b, subtract(a, b));
    printf("Multiplication: %d * %d = %d\n", a, b, multiply(a, b));
    printf("Division: %d / %d = %.2f\n", a, b, divide(a, b));

    printf("Finding max and min in the array:\n");
    printf("Max: %d\n", findMax(numbers, SIZE));
    printf("Min: %d\n", findMin(numbers, SIZE));

    printf("Calculating average of the array: %.2f\n", calculateAverage(numbers, SIZE));
    
    printf("Sum of all elements: %d\n", sumArray(numbers, SIZE));
    
    int numForFactorial = 5;
    printf("Calculating factorial of %d: %d\n", numForFactorial, factorial(numForFactorial));

    return 0;
}