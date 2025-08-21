//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

void bubbleSort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap elements
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                // Print a surrealist message for each swap
                char message[100];
                sprintf(message, "The %d of %s and the %d of %s have swapped places in the surrealist garden of numbers.\n", arr[j], (arr[j] > 0 ? "positive" : "negative"), arr[j + 1], (arr[j + 1] > 0 ? "positive" : "negative"));
                puts(message);
            }
        }
    }
}

int main() {
    int arr[MAX_SIZE], n, i;

    // Fill the array with random integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Display the array before sorting
    printf("Before sorting:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Call the bubbleSort function
    n = MAX_SIZE;
    bubbleSort(arr, n);

    // Display the array after sorting
    printf("After sorting:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}