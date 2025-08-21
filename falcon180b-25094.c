//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int main() {

    int n, i, j, min_idx, min_value;
    int arr[MAX_SIZE];

    // Fill array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Prompt user for array size
    printf("Enter array size (between 1 and %d): ", MAX_SIZE);
    scanf("%d", &n);

    // Validate user input
    if (n < 1 || n > MAX_SIZE) {
        printf("Invalid array size.\n");
        return 1;
    }

    // Sort array in descending order
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        min_value = arr[i];
        for (j = i + 1; j < n; j++) {
            if (arr[j] > min_value) {
                min_idx = j;
                min_value = arr[j];
            }
        }
        if (min_idx!= i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }

    // Print sorted array
    printf("Sorted array in descending order:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}