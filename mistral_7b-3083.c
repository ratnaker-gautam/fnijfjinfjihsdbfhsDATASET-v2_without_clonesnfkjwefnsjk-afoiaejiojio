//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void init_array(int arr[ARRAY_SIZE]);
int sum_array(int arr[ARRAY_SIZE]);
int max_array(int arr[ARRAY_SIZE]);
int min_array(int arr[ARRAY_SIZE]);

int main(void) {
    int arr[ARRAY_SIZE];
    clock_t start, end;

    start = clock();
    init_array(arr);

    printf("Sum: %d\n", sum_array(arr));
    printf("Max: %d\n", max_array(arr));
    printf("Min: %d\n", min_array(arr));

    end = clock();
    printf("Time elapsed: %f ms\n", (end - start) / 1000.0);

    return 0;
}

void init_array(int arr[ARRAY_SIZE]) {
    srand(time(NULL));
    int i;
    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 101;
    }
}

int sum_array(int arr[ARRAY_SIZE]) {
    int i, sum = 0;
    for (i = 0; i < ARRAY_SIZE; i++) {
        sum += arr[i];
    }
    return sum;
}

int max_array(int arr[ARRAY_SIZE]) {
    int i, max = arr[0];
    for (i = 0; i < ARRAY_SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int min_array(int arr[ARRAY_SIZE]) {
    int i, min = arr[0];
    for (i = 0; i < ARRAY_SIZE; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}