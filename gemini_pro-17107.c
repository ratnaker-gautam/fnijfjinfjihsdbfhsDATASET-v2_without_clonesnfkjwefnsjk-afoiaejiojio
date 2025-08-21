//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMS 100

int main(void) {
    int nums[MAX_NUMS];
    int i, j, k;
    int n;

    // Initialize the array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_NUMS; i++) {
        nums[i] = rand() % 100;
    }

    // Print the array
    printf("Original array:\n");
    for (i = 0; i < MAX_NUMS; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    // Sort the array in ascending order
    for (i = 0; i < MAX_NUMS; i++) {
        for (j = i + 1; j < MAX_NUMS; j++) {
            if (nums[i] > nums[j]) {
                int temp = nums[i];
                nums[i] = nums[j];
                nums[j] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_NUMS; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    // Find the Fibonacci sequence in the sorted array
    n = 0;
    for (i = 0; i < MAX_NUMS; i++) {
        if (i == 0 || i == 1) {
            continue;
        }
        if (nums[i] == nums[i - 1] + nums[i - 2]) {
            n++;
        }
    }

    // Print the number of Fibonacci numbers found
    printf("Number of Fibonacci numbers found: %d\n", n);

    return 0;
}