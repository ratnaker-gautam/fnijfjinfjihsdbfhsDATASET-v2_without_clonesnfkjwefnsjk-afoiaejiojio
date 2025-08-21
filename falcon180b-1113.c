//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 100
#define MAX_VALUE 1000

int main() {
    int i, j, k, n;
    double sum = 0, average, deviation;
    int arr[SIZE];
    int max_index = 0, min_index = 0, max_value = 0, min_value = MAX_VALUE;
    int frequency[MAX_VALUE] = {0};

    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % MAX_VALUE;
        if (arr[i] > max_value) {
            max_value = arr[i];
            max_index = i;
        }
    }

    printf("Original Array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    for (i = 0; i < SIZE; i++) {
        frequency[arr[i]]++;
    }

    printf("\nFrequency of each element:\n");
    for (i = 0; i <= MAX_VALUE; i++) {
        if (frequency[i] > 0) {
            printf("%d occurs %d times\n", i, frequency[i]);
        }
    }

    for (i = 0; i < SIZE; i++) {
        sum += arr[i];
    }

    average = sum / SIZE;
    printf("\nAverage: %.2f\n", average);

    for (i = 0; i < SIZE; i++) {
        deviation = fabs(arr[i] - average);
        if (deviation > 0 && deviation < deviation) {
            deviation = deviation;
        }
    }

    printf("\nStandard Deviation: %.2f\n", deviation);

    printf("\nSorted Array:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = i + 1; j < SIZE; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}