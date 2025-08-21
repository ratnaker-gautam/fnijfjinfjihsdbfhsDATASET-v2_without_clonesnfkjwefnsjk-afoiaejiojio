//Falcon-180B DATASET v1.0 Category: Educational ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n, i, j, count = 0;
    int arr[100];
    int sum = 0;
    int product = 1;

    // Generating random numbers
    srand(time(NULL));
    for(i = 0; i < 100; i++) {
        arr[i] = rand() % 100;
    }

    // Printing the array
    printf("Random array: ");
    for(i = 0; i < 100; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Finding the sum of all elements
    for(i = 0; i < 100; i++) {
        sum += arr[i];
    }
    printf("Sum of all elements: %d\n", sum);

    // Finding the product of all elements
    for(i = 0; i < 100; i++) {
        product *= arr[i];
    }
    printf("Product of all elements: %d\n", product);

    // Finding the average of all elements
    for(i = 0; i < 100; i++) {
        sum += arr[i];
    }
    printf("Average of all elements: %.2f\n", (float)sum/100);

    // Finding the number of even numbers
    for(i = 0; i < 100; i++) {
        if(arr[i] % 2 == 0) {
            count++;
        }
    }
    printf("Number of even numbers: %d\n", count);

    return 0;
}