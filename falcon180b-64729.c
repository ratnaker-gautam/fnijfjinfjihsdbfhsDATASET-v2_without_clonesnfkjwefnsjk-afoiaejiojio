//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100000

void bucket_sort(int arr[], int size) {
    int i, j, max, min;
    int *bucket[10]; // create 10 buckets

    for (i = 0; i < 10; i++) {
        bucket[i] = (int *) malloc(sizeof(int) * size); // allocate memory for each bucket
    }

    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100; // generate random numbers between 0 and 99
    }

    for (i = 0; i < size; i++) {
        max = arr[i];
        min = arr[i];
        for (j = i + 1; j < size; j++) {
            if (arr[j] > max) {
                max = arr[j];
            } else if (arr[j] < min) {
                min = arr[j];
            }
        }
        bucket[(max - min) / 10] = (int *) realloc(bucket[(max - min) / 10], sizeof(int) * (i + 1));
        bucket[(max - min) / 10][i] = arr[i];
    }

    for (i = 0; i < size; i++) {
        arr[i] = bucket[(arr[i] - min) / 10][i];
    }
}

int main() {
    int arr[SIZE];
    int i;
    clock_t start, end;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100; // generate random numbers between 0 and 99
    }

    start = clock();
    bucket_sort(arr, SIZE);
    end = clock();

    printf("Bucket Sort took %f seconds to complete.\n", (double) (end - start) / CLOCKS_PER_SEC);

    return 0;
}