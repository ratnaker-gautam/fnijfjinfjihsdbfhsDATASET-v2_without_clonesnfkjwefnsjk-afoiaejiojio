//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return min + (rand() % (max - min + 1));
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate 100 random numbers between 1 and 100
    int numbers[100];
    for (int i = 0; i < 100; i++) {
        numbers[i] = rand_int(1, 100);
    }

    // Print the original array
    printf("Original array:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Sort the array in ascending order
    for (int i = 0; i < 100; i++) {
        for (int j = i + 1; j < 100; j++) {
            if (numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Find the median of the sorted array
    int median;
    if (100 % 2 == 0) {
        median = (numbers[100 / 2] + numbers[100 / 2 - 1]) / 2;
    } else {
        median = numbers[100 / 2];
    }

    // Print the median
    printf("Median: %d\n", median);

    return 0;
}