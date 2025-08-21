//Falcon2-11B DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <math.h>

// Benchmarking functions
int benchmark_addition(int a, int b) {
    int sum = a + b;
    return sum;
}

double benchmark_subtraction(double a, double b) {
    double difference = a - b;
    return difference;
}

int benchmark_multiplication(int a, int b) {
    int product = a * b;
    return product;
}

double benchmark_division(double a, double b) {
    double quotient = a / b;
    return quotient;
}

void benchmark_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    // Benchmarking operations
    int a = 10;
    int b = 5;
    int sum = benchmark_addition(a, b);
    double difference = benchmark_subtraction(a, b);
    int product = benchmark_multiplication(a, b);
    double quotient = benchmark_division(a, b);
    int array[] = {2, 4, 6, 8, 10};
    int size = sizeof(array) / sizeof(array[0]);
    benchmark_sort(array, size);

    // Print results
    printf("Sum: %d\n", sum);
    printf("Difference: %.2f\n", difference);
    printf("Product: %d\n", product);
    printf("Quotient: %.2f\n", quotient);
    printf("Sorted Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}