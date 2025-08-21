//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000
#define ARRAY_SIZE 100000

void matrix_multiply(int a[SIZE][SIZE], int b[SIZE][SIZE], int c[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            c[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void sort_array(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

unsigned long long factorial(int n) {
    if (n == 0 || n == 1)
        return 1;
    return n * factorial(n - 1);
}

void benchmark_matrix_multiplication() {
    int a[SIZE][SIZE], b[SIZE][SIZE], c[SIZE][SIZE];
    
    // Initialize matrices
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            a[i][j] = rand() % 10;
            b[i][j] = rand() % 10;
        }

    clock_t start = clock();
    matrix_multiply(a, b, c);
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix Multiplication Time: %.6f seconds\n", time_spent);
}

void benchmark_sorting() {
    int *arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % ARRAY_SIZE;
    }

    clock_t start = clock();
    sort_array(arr, ARRAY_SIZE);
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Sorting Time: %.6f seconds\n", time_spent);
    
    free(arr);
}

void benchmark_factorial() {
    int n = 20; // Change this for a larger factorial if needed
    clock_t start = clock();
    unsigned long long result = factorial(n);
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Factorial of %d is %llu\n", n, result);
    printf("Factorial Calculation Time: %.6f seconds\n", time_spent);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("Benchmarking Different Operations:\n");
    benchmark_matrix_multiplication();
    benchmark_sorting();
    benchmark_factorial();

    return 0;
}