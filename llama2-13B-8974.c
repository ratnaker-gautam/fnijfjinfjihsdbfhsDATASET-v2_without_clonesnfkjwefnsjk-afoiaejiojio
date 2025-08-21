//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 1000
#define M 100

int main() {
    srand(time(NULL));

    int arr[N];
    for (int i = 0; i < N; i++) {
        arr[i] = rand() % M;
    }

    int sum = 0;
    for (int i = 0; i < N; i++) {
        sum += arr[i];
    }

    double avg = (double)sum / N;
    printf("The average of the array is: %f\n", avg);

    int max_idx = -1;
    int max_val = -1;
    for (int i = 0; i < N; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
            max_idx = i;
        }
    }
    printf("The maximum value in the array is: %d\n", max_val);

    int count = 0;
    for (int i = 0; i < N; i++) {
        if (arr[i] % 2 == 0) {
            count++;
        }
    }
    printf("The number of even numbers in the array is: %d\n", count);

    int idx = 0;
    int curr = 0;
    for (int i = 0; i < N; i++) {
        if (arr[i] == curr) {
            idx++;
        } else {
            curr = arr[i];
            idx = 0;
        }
    }
    printf("The number of consecutive equal values in the array is: %d\n", idx);

    return 0;
}