//GEMINI-pro DATASET v1.0 Category: Educational ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create an array of integers
    int arr[MAX_SIZE];

    // Fill the array with random numbers
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print the array in a surrealist style
    printf("The array of integers, a surrealist symphony:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
        if (arr[i] % 2 == 0) {
            printf("even, ");
        } else {
            printf("odd, ");
        }
        if (arr[i] % 3 == 0) {
            printf("divisible by three, ");
        }
        if (arr[i] % 5 == 0) {
            printf("divisible by five, ");
        }
        printf("\n");
    }

    // Find the maximum and minimum values in the array
    int max = arr[0];
    int min = arr[0];
    for (int i = 1; i < MAX_SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Print the maximum and minimum values in a surrealist style
    printf("\nThe maximum value, a celestial peak: %d\n", max);
    printf("The minimum value, an abyssal trough: %d\n", min);

    // Sort the array in descending order
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = i + 1; j < MAX_SIZE; j++) {
            if (arr[i] < arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Print the sorted array in a surrealist style
    printf("\nThe sorted array, a cosmic tapestry:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
        if (i % 10 == 9) {
            printf("\n");
        }
    }

    return 0;
}