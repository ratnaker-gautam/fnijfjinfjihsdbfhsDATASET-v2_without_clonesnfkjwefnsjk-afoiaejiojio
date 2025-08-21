//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000
#define ITERATIONS 10

// Function to calculate the sum of squares of numbers in an array
double sum_of_squares(int arr[], int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += pow(arr[i], 2);
    }
    return sum;
}

// Function to generate a random array of integers
void generate_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int main() {
    int arr[SIZE];
    double sum;

    // Initialize array with random integers
    generate_array(arr, SIZE);

    // Calculate the sum of squares using the naive approach
    clock_t start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        sum = sum_of_squares(arr, SIZE);
    }
    double elapsed = (double) (clock() - start) / CLOCKS_PER_SEC;
    printf("Naive approach took %.6f seconds\n", elapsed);

    // Calculate the sum of squares using the divide and conquer approach
    start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        sum = 0;
        for (int j = 0; j < SIZE / 2; j++) {
            sum += sum_of_squares(arr, j) + sum_of_squares(arr + j, SIZE - j);
        }
    }
    elapsed = (double) (clock() - start) / CLOCKS_PER_SEC;
    printf("Divide and conquer approach took %.6f seconds\n", elapsed);

    return 0;
}