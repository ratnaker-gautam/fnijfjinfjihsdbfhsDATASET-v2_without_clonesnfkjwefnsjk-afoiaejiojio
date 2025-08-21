//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int rand_float(float min, float max) {
    return (rand() % 1000) * (max - min) / 1000 + min;
}

int compare(const void *a, const void *b) {
    int ia = *(int *)a;
    int ib = *(int *)b;
    return ia - ib;
}

void bucket_sort(int *arr, int size) {
    int *bucket = calloc(MAX_SIZE, sizeof(int));
    int max = arr[0];
    int min = arr[0];

    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    int range = max - min + 1;
    int bucket_size = range / size;

    for (int i = 0; i < size; i++) {
        arr[i] = rand_int(min, max);
    }

    for (int i = 0; i < size; i++) {
        int index = arr[i] / bucket_size;
        bucket[index]++;
    }

    for (int i = 1; i < size; i++) {
        bucket[i] += bucket[i - 1];
    }

    for (int i = size - 1; i >= 0; i--) {
        arr[bucket[arr[i] / bucket_size] - 1] = arr[i];
        bucket[arr[i] / bucket_size]--;
    }

    free(bucket);
}

int main() {
    int size = rand() % MAX_SIZE + 1;
    int *arr = calloc(size, sizeof(int));

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        arr[i] = rand_int(1, 100000);
    }

    bucket_sort(arr, size);

    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}