//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_RANGE 1000000

int main() {
    int i, j, n, range;
    int *arr;
    clock_t start, end;

    printf("Enter the size of the array: ");
    scanf("%d", &n);

    printf("Enter the range of the array: ");
    scanf("%d", &range);

    arr = (int *)malloc(n * sizeof(int));

    if (arr == NULL) {
        printf("Memory error\n");
        return 0;
    }

    srand(time(NULL));

    for (i = 0; i < n; i++) {
        arr[i] = rand() % range;
    }

    start = clock();
    bucket_sort(arr, n, range);
    end = clock();

    printf("Time taken: %.6fs\n", (double)(end - start) / CLOCKS_PER_SEC);

    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}

void bucket_sort(int *arr, int n, int range) {
    int i, j, k;
    int *bucket[MAX_RANGE];

    for (i = 0; i < MAX_RANGE; i++) {
        bucket[i] = (int *)malloc(n * sizeof(int));
    }

    for (i = 0; i < n; i++) {
        k = arr[i] / range;
        bucket[k][j] = arr[i];
        j++;
    }

    for (i = 0; i < MAX_RANGE; i++) {
        j = 0;
        for (k = 0; k < n; k++) {
            arr[k] = bucket[i][j];
            j++;
        }
    }
}