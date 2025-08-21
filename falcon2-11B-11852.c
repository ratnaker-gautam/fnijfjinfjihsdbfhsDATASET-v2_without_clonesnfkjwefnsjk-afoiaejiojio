//Falcon2-11B DATASET v1.0 Category: Digital signal processing ; Style: rigorous
#include <stdio.h>
#include <math.h>

int main() {
    // Create two arrays of size 10 containing random integers between 0 and 9
    int arr1[10], arr2[10];
    for (int i = 0; i < 10; i++) {
        arr1[i] = rand() % 10;
        arr2[i] = rand() % 10;
    }

    // Create an array of size 10 containing random integers between 0 and 9
    int arr3[10];
    for (int i = 0; i < 10; i++) {
        arr3[i] = rand() % 10;
    }

    // Sort array1 in ascending order
    int temp;
    for (int i = 0; i < 10; i++) {
        for (int j = i+1; j < 10; j++) {
            if (arr1[i] > arr1[j]) {
                temp = arr1[i];
                arr1[i] = arr1[j];
                arr1[j] = temp;
            }
        }
    }

    // Sort array2 in descending order
    for (int i = 0; i < 10; i++) {
        for (int j = i+1; j < 10; j++) {
            if (arr2[i] > arr2[j]) {
                temp = arr2[i];
                arr2[i] = arr2[j];
                arr2[j] = temp;
            }
        }
    }

    // Find the product of the two sorted arrays
    int result = 1;
    for (int i = 0; i < 10; i++) {
        result *= arr1[i] * arr2[i];
    }

    printf("The product of the two sorted arrays is: %d\n", result);

    return 0;
}