//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000

/* Function to calculate the sum of squares of even numbers */
double sum_of_squares(int arr[], int n) {
    double sum = 0.0;
    int i;
    for (i = 0; i < n; i++) {
        if (arr[i] % 2 == 0) {
            sum += pow(arr[i], 2);
        }
    }
    return sum;
}

int main() {
    int i, j;
    int *arr;
    double start_time, end_time, total_time;

    /* Allocate memory for the array */
    arr = (int *)malloc(SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    /* Initialize the array with random even numbers */
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    /* Calculate the sum of squares of even numbers */
    start_time = clock();
    for (i = 0; i < SIZE; i += 2) {
        sum_of_squares(arr, SIZE);
    }
    end_time = clock();
    total_time = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;

    /* Print the result */
    printf("Time taken to calculate the sum of squares of even numbers: %lf seconds\n", total_time);

    /* Free the memory allocated for the array */
    free(arr);

    return 0;
}