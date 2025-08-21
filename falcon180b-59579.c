//Falcon-180B DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MAX_VALUE 100

int main() {
    int arr[SIZE];
    int i, j, num, sum = 0;
    float mean, median, mode;
    int freq[MAX_VALUE] = {0};

    // Initializing array with random numbers between 1 and 100
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        num = rand() % MAX_VALUE + 1;
        arr[i] = num;
        freq[num - 1]++;
    }

    // Calculating mean
    for (i = 0; i < SIZE; i++) {
        sum += arr[i];
    }
    mean = (float)sum / SIZE;

    // Calculating median
    int median_index = SIZE / 2;
    if (SIZE % 2 == 0) {
        median = (arr[median_index - 1] + arr[median_index]) / 2.0;
    } else {
        median = arr[median_index];
    }

    // Calculating mode
    int max_freq = 0;
    for (i = 0; i < MAX_VALUE; i++) {
        if (freq[i] > max_freq) {
            max_freq = freq[i];
            mode = i + 1;
        }
    }

    // Printing results
    printf("Randomly generated array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("\nMean: %.2f\n", mean);
    printf("Median: %.2f\n", median);
    printf("Mode: %d\n", mode);

    return 0;
}