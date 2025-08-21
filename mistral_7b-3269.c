//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void initArray(int arr[]);
int sumOfSquares(int arr[]);
int findMax(int arr[]);

int main() {
    int arr[ARRAY_SIZE];

    initArray(arr);
    printf("Sum of squares: %d\n", sumOfSquares(arr));
    printf("Maximum element: %d\n", findMax(arr));

    return 0;
}

void initArray(int arr[]) {
    int i;

    srand(time(NULL));

    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 101;
    }
}

int sumOfSquares(int arr[]) {
    int i, sum = 0;

    for (i = 0; i < ARRAY_SIZE; i++) {
        sum += (arr[i] * arr[i]);
    }

    return sum;
}

int findMax(int arr[]) {
    int i, max = arr[0];

    for (i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    return max;
}