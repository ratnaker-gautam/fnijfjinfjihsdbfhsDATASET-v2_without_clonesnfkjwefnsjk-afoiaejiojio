//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void bucket_sort(int arr[], int n) {
    int i, j;
    int range = 0;
    int *buckets[MAX_SIZE];

    for (i = 0; i < n; i++) {
        if (arr[i] > range) {
            range = arr[i];
        }
    }

    for (i = 0; i < MAX_SIZE; i++) {
        buckets[i] = malloc(n * sizeof(int));
    }

    for (i = 0; i < n; i++) {
        j = arr[i] * MAX_SIZE / range;
        buckets[j] = realloc(buckets[j], (j+1) * sizeof(int));
        buckets[j][j] = arr[i];
    }

    for (i = 0; i < n; i++) {
        arr[i] = buckets[arr[i] * MAX_SIZE / range][0];
    }

    for (i = 0; i < MAX_SIZE; i++) {
        free(buckets[i]);
    }
}

void print_array(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int i, n;
    int arr[MAX_SIZE];

    srand(time(NULL));

    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    print_array(arr, MAX_SIZE);
    bucket_sort(arr, MAX_SIZE);
    print_array(arr, MAX_SIZE);

    return 0;
}