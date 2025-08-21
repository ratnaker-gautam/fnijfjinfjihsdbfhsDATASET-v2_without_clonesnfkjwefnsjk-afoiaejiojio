//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 1000

int main() {
    int i, j, k;
    int arr[N];
    int max = 0;
    int min = 1000;
    double avg = 0;
    double stddev = 0;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        arr[i] = rand() % 100;
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    for (i = 0; i < N; i++) {
        for (j = i + 1; j < N; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    for (i = 0; i < N; i++) {
        avg += arr[i];
    }
    avg /= N;

    for (i = 0; i < N; i++) {
        stddev += pow(arr[i] - avg, 2);
    }
    stddev /= N;

    printf("Max: %d\n", max);
    printf("Min: %d\n", min);
    printf("Average: %f\n", avg);
    printf("Standard Deviation: %f\n", sqrt(stddev));

    return 0;
}