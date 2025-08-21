//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    //initialize random seed
    srand(time(NULL));

    //define array size
    int size = 10;

    //initialize array with random numbers
    int arr[size];
    for(int i=0; i<size; i++) {
        arr[i] = rand()%100;
    }

    //print original array
    printf("Original array:\n");
    for(int i=0; i<size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    //sort array in ascending order
    for(int i=0; i<size-1; i++) {
        for(int j=i+1; j<size; j++) {
            if(arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    //print sorted array
    printf("Sorted array in ascending order:\n");
    for(int i=0; i<size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    //sort array in descending order
    for(int i=0; i<size-1; i++) {
        for(int j=i+1; j<size; j++) {
            if(arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    //print sorted array
    printf("Sorted array in descending order:\n");
    for(int i=0; i<size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    //calculate sum of array
    int sum = 0;
    for(int i=0; i<size; i++) {
        sum += arr[i];
    }

    //calculate average of array
    float avg = (float)sum/size;

    //print sum and average
    printf("Sum of array: %d\n", sum);
    printf("Average of array: %.2f\n", avg);

    //calculate product of array
    int prod = 1;
    for(int i=0; i<size; i++) {
        prod *= arr[i];
    }

    //print product
    printf("Product of array: %d\n", prod);

    return 0;
}