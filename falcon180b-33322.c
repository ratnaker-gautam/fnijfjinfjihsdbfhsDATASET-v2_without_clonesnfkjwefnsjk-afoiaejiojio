//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10000000
#define ARRAY_SIZE 1000

int main() {
    int i, j, count = 0;
    int arr[ARRAY_SIZE];
    int sum = 0;
    int *ptr;
    int max_index = 0;

    srand(time(NULL));

    // Generate random array
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % MAX;
    }

    // Sort the array in ascending order
    for (i = 0; i < ARRAY_SIZE; i++) {
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Calculate the sum of all elements in the array
    for (i = 0; i < ARRAY_SIZE; i++) {
        sum += arr[i];
    }

    // Find the maximum value in the array
    for (i = 0; i < ARRAY_SIZE; i++) {
        if (arr[i] > max_index) {
            max_index = arr[i];
        }
    }

    // Calculate the average of all elements in the array
    double avg = (double) sum / ARRAY_SIZE;

    // Calculate the median of all elements in the array
    int median = (int) (avg * ARRAY_SIZE / 2);

    // Print the results
    printf("The sum of all elements in the array is: %d\n", sum);
    printf("The maximum value in the array is: %d\n", max_index);
    printf("The average of all elements in the array is: %.2f\n", avg);
    printf("The median of all elements in the array is: %d\n", median);

    return 0;
}