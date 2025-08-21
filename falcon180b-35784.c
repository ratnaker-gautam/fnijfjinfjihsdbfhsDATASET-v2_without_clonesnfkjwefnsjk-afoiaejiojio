//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int arr[MAX_SIZE];
    int i;
    int sum = 0;
    int num;
    int n;
    int start_time, end_time;
    double elapsed_time;

    // Initialize the array with random numbers
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Get the size of the array from the user
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Call the function to calculate the sum of the array
    start_time = clock();
    sum = calculate_sum(arr, n);
    end_time = clock();

    // Calculate the elapsed time
    elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print the result
    printf("The sum of the array is: %d\n", sum);
    printf("The elapsed time is: %lf seconds\n", elapsed_time);

    return 0;
}

int calculate_sum(int arr[], int n) {
    int i;
    int sum = 0;

    // Calculate the sum of the array
    for (i = 0; i < n; i++) {
        sum += arr[i];
    }

    return sum;
}