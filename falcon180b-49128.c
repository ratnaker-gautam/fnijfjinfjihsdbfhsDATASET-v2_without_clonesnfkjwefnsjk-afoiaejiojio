//Falcon-180B DATASET v1.0 Category: Sorting ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX 100

int arr[MAX];
int part[2][MAX];
int me;

void merge(int low, int mid, int high) {
    int i = low, j = mid + 1, k = low;

    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            part[me][k++] = arr[i++];
        } else {
            part[me][k++] = arr[j++];
        }
    }

    while (i <= mid) {
        part[me][k++] = arr[i++];
    }

    while (j <= high) {
        part[me][k++] = arr[j++];
    }
}

void mergeSort(int low, int high) {
    if (low < high) {
        int mid = low + (high - low) / 2;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *) mergeSort, (void *) &mid);
        mergeSort(low, mid - 1);

        pthread_join(thread_id, NULL);
        merge(low, mid, high);
    }
}

void *mergeSortHelper(void *param) {
    int mid = *((int *) param);
    mergeSort(mid, MAX - 1);
    pthread_exit(0);
}

int main() {
    int i;
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    pthread_t thread_id[2];
    me = 0;
    int mid = MAX / 2;

    pthread_create(&thread_id[0], NULL, (void *) mergeSortHelper, (void *) &mid);
    mergeSort(0, mid - 1);

    pthread_join(thread_id[0], NULL);
    merge(0, mid, MAX - 1);

    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}