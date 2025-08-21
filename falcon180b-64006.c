//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

// Function to calculate the sum of an array
long long int sum_array(int arr[], int size) {
    long long int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

int main(int argc, char *argv[]) {
    int *arr;
    long long int sum;
    double elapsed_time;

    // Allocate memory for the array
    arr = (int *) malloc(SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    // Fill the array with random numbers
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Calculate the sum of the array using a loop
    sum = 0;
    for (int i = 0; i < SIZE; i++) {
        sum += arr[i];
    }
    printf("Sum of array using loop: %lld\n", sum);

    // Calculate the sum of the array using recursion
    sum = sum_array(arr, SIZE);
    printf("Sum of array using recursion: %lld\n", sum);

    // Measure the time taken to calculate the sum using a loop
    clock_t start_time = clock();
    for (int i = 0; i < SIZE; i++) {
        sum += arr[i];
    }
    elapsed_time = (double) (clock() - start_time) / CLOCKS_PER_SEC;
    printf("Time taken to calculate sum using loop: %lf seconds\n", elapsed_time);

    // Measure the time taken to calculate the sum using recursion
    start_time = clock();
    sum = sum_array(arr, SIZE);
    elapsed_time = (double) (clock() - start_time) / CLOCKS_PER_SEC;
    printf("Time taken to calculate sum using recursion: %lf seconds\n", elapsed_time);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}