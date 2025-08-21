//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000
#define MIN 1
#define AVG (MAX + MIN) / 2

int main() {
    int arr[MAX];
    int sum = 0;
    int count = 0;
    double avg = 0.0;
    int max = MIN;
    int min = MAX;
    int i;

    // Fill array with random integers between MIN and MAX
    srand(time(NULL));
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % (MAX - MIN + 1) + MIN;
    }

    // Calculate sum and count of array elements
    for (i = 0; i < MAX; i++) {
        sum += arr[i];
        count++;
    }

    // Calculate average of array elements
    avg = (double) sum / count;

    // Find maximum and minimum elements in array
    for (i = 0; i < MAX; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    // Print results
    printf("Sum of array elements: %d\n", sum);
    printf("Average of array elements: %.2f\n", avg);
    printf("Maximum element in array: %d\n", max);
    printf("Minimum element in array: %d\n", min);

    return 0;
}