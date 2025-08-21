//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main(void) {
    int arr[SIZE];
    int i, j, temp, n;

    // Initialize the array with random numbers
    srand(time(NULL));
    for(i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Display the array
    printf("Original Array:\n");
    for(i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort the array in ascending order using bubble sort
    for(i = 0; i < SIZE-1; i++) {
        for(j = 0; j < SIZE-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }

    // Display the sorted array
    printf("Sorted Array:\n");
    for(i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate the sum and average of the array elements
    int sum = 0;
    for(i = 0; i < SIZE; i++) {
        sum += arr[i];
    }
    float avg = (float)sum / SIZE;
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", avg);

    // Calculate the product of the array elements
    int product = 1;
    for(i = 0; i < SIZE; i++) {
        product *= arr[i];
    }
    printf("Product: %d\n", product);

    // Calculate the maximum and minimum values in the array
    int max = arr[0], min = arr[0];
    for(i = 1; i < SIZE; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
        if(arr[i] < min) {
            min = arr[i];
        }
    }
    printf("Max: %d\n", max);
    printf("Min: %d\n", min);

    // Reverse the array
    for(i = 0; i < SIZE/2; i++) {
        temp = arr[i];
        arr[i] = arr[SIZE-1-i];
        arr[SIZE-1-i] = temp;
    }

    // Display the reversed array
    printf("Reversed Array:\n");
    for(i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}