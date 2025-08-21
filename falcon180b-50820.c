//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000
#define MAX_RANGE 1000

int main() {
    int arr[MAX_SIZE];
    int n, i, j, k, count, range, max_range;
    int sum = 0;
    int avg = 0;
    int min = 0;
    int max = 0;
    int mode = 0;
    int median = 0;
    int mid = 0;
    int left = 0;
    int right = 0;
    int temp = 0;
    int frequency = 0;
    int freq_arr[MAX_RANGE];
    int index = 0;
    int max_freq = 0;
    int mode_index = 0;
    double deviation = 0.0;

    srand(time(NULL));

    // Fill array with random integers
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_RANGE;
    }

    // Sort array in ascending order
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = i + 1; j < MAX_SIZE; j++) {
            if (arr[i] > arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Get range of array
    range = arr[MAX_SIZE - 1] - arr[0];

    // Get maximum range
    max_range = MAX_RANGE / 2;

    // Calculate sum of array
    for (i = 0; i < MAX_SIZE; i++) {
        sum += arr[i];
    }

    // Calculate average of array
    avg = sum / MAX_SIZE;

    // Calculate minimum of array
    min = arr[0];

    // Calculate maximum of array
    max = arr[MAX_SIZE - 1];

    // Calculate mode of array
    for (i = 0; i < MAX_SIZE; i++) {
        frequency = 1;
        for (j = i + 1; j < MAX_SIZE; j++) {
            if (arr[i] == arr[j]) {
                frequency++;
            }
        }
        if (frequency > max_freq) {
            max_freq = frequency;
            mode_index = i;
        }
    }
    mode = arr[mode_index];

    // Calculate median of array
    mid = MAX_SIZE / 2;
    if (MAX_SIZE % 2 == 0) {
        median = (arr[mid - 1] + arr[mid]) / 2;
    } else {
        median = arr[mid];
    }

    // Calculate standard deviation of array
    for (i = 0; i < MAX_SIZE; i++) {
        deviation += pow((arr[i] - avg), 2);
    }
    deviation = sqrt(deviation / MAX_SIZE);

    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Range: %d\n", range);
    printf("Maximum range: %d\n", max_range);
    printf("Sum: %d\n", sum);
    printf("Average: %lf\n", avg);
    printf("Minimum: %d\n", min);
    printf("Maximum: %d\n", max);
    printf("Mode: %d\n", mode);
    printf("Median: %d\n", median);
    printf("Standard deviation: %lf\n", deviation);

    return 0;
}