//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000000

int main() {
    int arr[MAX];
    int i, j, n;
    clock_t start, end;

    // fill array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    // sort array
    for (i = 0; i < MAX - 1; i++) {
        for (j = i + 1; j < MAX; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // measure time taken to sort array
    start = clock();
    for (n = 0; n < 10; n++) {
        for (i = 0; i < MAX; i++) {
            if (arr[i] > 50) {
                printf("%d ", arr[i]);
            }
        }
    }
    end = clock();
    double time_taken = ((double) (end - start)) / CLOCKS_PER_SEC;

    // print sorted array
    printf("\n");
    for (i = 0; i < MAX; i++) {
        if (arr[i] > 50) {
            printf("%d ", arr[i]);
        }
    }

    printf("\nTime taken to sort array: %.6f seconds\n", time_taken);

    return 0;
}