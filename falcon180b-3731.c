//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_SIZE 10000

int arr[MAX_SIZE];
int thread_arr[MAX_THREADS][MAX_SIZE];
int thread_count = 0;

void merge(int *arr, int start, int mid, int end) {
    int i = start;
    int j = mid + 1;
    int k = start;

    while (i <= mid && j <= end) {
        if (arr[i] < arr[j]) {
            thread_arr[thread_count][k++] = arr[i++];
        } else {
            thread_arr[thread_count][k++] = arr[j++];
        }
    }

    while (i <= mid) {
        thread_arr[thread_count][k++] = arr[i++];
    }

    while (j <= end) {
        thread_arr[thread_count][k++] = arr[j++];
    }
}

void merge_sort(int *arr, int start, int end) {
    if (start < end) {
        int mid = start + (end - start) / 2;

        merge_sort(arr, start, mid);
        merge_sort(arr, mid + 1, end);

        merge(arr, start, mid, end);
    }
}

void *thread_merge_sort(void *param) {
    int start = ((int)param / MAX_SIZE) * MAX_SIZE;
    int end = start + MAX_SIZE - 1;
    merge_sort(arr, start, end);
}

int main() {
    int i;

    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100000;
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&thread_arr[i][0], NULL, thread_merge_sort, (void *)i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(thread_arr[i][0], NULL);
    }

    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}