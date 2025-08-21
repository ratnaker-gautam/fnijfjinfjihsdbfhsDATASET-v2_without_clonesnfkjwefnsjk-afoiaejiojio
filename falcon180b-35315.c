//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define REPEAT 10

int main() {
    int *arr;
    int i, j;
    clock_t start, end;
    double cpu_time_used;

    srand(time(0));

    arr = (int *)malloc(SIZE * sizeof(int));

    if (arr == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Unsorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (j = 0; j < REPEAT; j++) {
        start = clock();
        for (i = 0; i < SIZE - 1; i++) {
            int temp;
            int k = i;
            while (k < SIZE - 1 && arr[k] < arr[k + 1]) {
                k++;
            }
            if (k!= i) {
                temp = arr[i];
                arr[i] = arr[k];
                arr[k] = temp;
            }
        }
        end = clock();
        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
        printf("Time taken for pass %d: %f seconds\n", j + 1, cpu_time_used);
    }

    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);

    return 0;
}