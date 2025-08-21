//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_ELEMENTS 1000

typedef struct {
    int *arr;
    int size;
    int num_threads;
} bucket_sort_data;

void *thread_sort(void *args) {
    int i, j, k;
    int *arr = ((bucket_sort_data *)args)->arr;
    int size = ((bucket_sort_data *)args)->size;
    int num_threads = ((bucket_sort_data *)args)->num_threads;
    int bucket_size = size / num_threads;

    for (i = 0; i < num_threads; i++) {
        for (j = i * bucket_size; j < (i + 1) * bucket_size && j < size; j++) {
            for (k = j; k > 0 && arr[k - 1] > arr[k]; k--) {
                int temp = arr[k - 1];
                arr[k - 1] = arr[k];
                arr[k] = temp;
            }
        }
    }

    pthread_exit(NULL);
}

void bucket_sort(int *arr, int size, int num_threads) {
    pthread_t threads[MAX_THREADS];
    bucket_sort_data data;

    data.arr = arr;
    data.size = size;
    data.num_threads = num_threads;

    int i;
    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_sort, &data);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    int arr[] = {5, 2, 8, 3, 1, 6, 9, 0, 7, 4};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    bucket_sort(arr, size, 4);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}