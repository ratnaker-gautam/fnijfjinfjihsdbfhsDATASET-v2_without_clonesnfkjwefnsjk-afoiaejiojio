//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_INT 1000000

int main() {
    int arr[MAX_SIZE];
    int size;
    int sum = 0;
    int max = 0;
    int min = MAX_INT;
    int avg;
    int i;

    // Fill array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_INT;
    }

    // Get array size from user
    printf("Enter size of array: ");
    scanf("%d", &size);

    // Check if size is valid
    if (size > MAX_SIZE || size <= 0) {
        printf("Invalid array size.\n");
        return 1;
    }

    // Calculate sum, max, min and average
    for (i = 0; i < size; i++) {
        sum += arr[i];
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    avg = sum / size;

    // Print results
    printf("Sum: %d\n", sum);
    printf("Max: %d\n", max);
    printf("Min: %d\n", min);
    printf("Average: %d\n", avg);

    return 0;
}