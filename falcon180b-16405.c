//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10

int main() {
    int i, j, k;
    int arr[SIZE][SIZE];
    int sum = 0;
    int prod = 1;
    int diff = 0;
    int quot = 0;
    int rem = 0;

    // Initialize the array with random numbers
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            arr[i][j] = rand() % 100;
        }
    }

    // Display the original array
    printf("Original Array:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    // Calculate the sum of all elements in the array
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            sum += arr[i][j];
        }
    }
    printf("\nSum of all elements: %d\n", sum);

    // Calculate the product of all elements in the array
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            prod *= arr[i][j];
        }
    }
    printf("Product of all elements: %d\n", prod);

    // Calculate the difference between the maximum and minimum elements in the array
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (arr[i][j] > diff) {
                diff = arr[i][j];
            } else if (arr[i][j] < diff) {
                diff = arr[i][j];
            }
        }
    }
    printf("Difference between max and min elements: %d\n", diff);

    // Calculate the quotient and remainder of the sum divided by the product
    quot = sum / prod;
    rem = sum % prod;
    printf("Quotient of sum and product: %d\n", quot);
    printf("Remainder of sum and product: %d\n", rem);

    return 0;
}