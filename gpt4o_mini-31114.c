//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000
#define MATRIX_SIZE 100

// Function Prototypes
void bubbleSort(int arr[], int n);
int linearSearch(int arr[], int n, int key);
void matrixMultiplication(int A[MATRIX_SIZE][MATRIX_SIZE], int B[MATRIX_SIZE][MATRIX_SIZE], int C[MATRIX_SIZE][MATRIX_SIZE]);

int main() {
    srand(time(NULL));
    
    // Benchmarking Bubble Sort
    int bubbleSortArray[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        bubbleSortArray[i] = rand() % 10000; // Random integer between 0 and 9999
    }

    clock_t start = clock();
    bubbleSort(bubbleSortArray, ARRAY_SIZE);
    clock_t end = clock();
    double bubbleSortTime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Bubble Sort executed in: %f seconds\n", bubbleSortTime);

    // Benchmarking Linear Search
    int searchKey = bubbleSortArray[ARRAY_SIZE / 2]; // Search for the middle element
    start = clock();
    int index = linearSearch(bubbleSortArray, ARRAY_SIZE, searchKey);
    end = clock();
    double linearSearchTime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Linear Search executed in: %f seconds; Key found at index: %d\n", linearSearchTime, index);

    // Benchmarking Matrix Multiplication
    int A[MATRIX_SIZE][MATRIX_SIZE], B[MATRIX_SIZE][MATRIX_SIZE], C[MATRIX_SIZE][MATRIX_SIZE];

    // Initialize matrices with random values
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            A[i][j] = rand() % 10; // Random integers between 0 and 9
            B[i][j] = rand() % 10;
        }
    }

    start = clock();
    matrixMultiplication(A, B, C);
    end = clock();
    double matrixMultiplicationTime = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix Multiplication executed in: %f seconds\n", matrixMultiplicationTime);

    return 0;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i; // Key found
        }
    }
    return -1; // Key not found
}

void matrixMultiplication(int A[MATRIX_SIZE][MATRIX_SIZE], int B[MATRIX_SIZE][MATRIX_SIZE], int C[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            C[i][j] = 0; // Initialize the result matrix element
            for (int k = 0; k < MATRIX_SIZE; k++) {
                C[i][j] += A[i][k] * B[k][j]; // Perform multiplication and addition
            }
        }
    }
}