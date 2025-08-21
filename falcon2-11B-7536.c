//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

int main() {
    int arr[SIZE] = {3, 5, 7, 2, 4, 8, 1, 6, 9, 0};

    int min_val = arr[0];
    int max_val = arr[0];

    for (int i = 1; i < SIZE; i++) {
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    int buckets[max_val + 1][SIZE];
    int i, j;

    for (i = 0; i <= max_val; i++) {
        for (j = 0; j < SIZE; j++) {
            buckets[i][j] = 0;
        }
    }

    for (i = 0; i < SIZE; i++) {
        int index = (arr[i] - min_val) / (max_val - min_val);
        buckets[index][i]++;
    }

    int min_index = 0;
    for (i = 0; i < max_val; i++) {
        if (buckets[i][0] > buckets[i][0]) {
            min_index = i;
        }
    }

    for (i = 0; i < SIZE; i++) {
        arr[i] = min_index;
    }

    printf("Sorted array: \n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}