//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_THREADS 4

int A[MAX_SIZE];
int B[MAX_SIZE];
int C[MAX_SIZE];

void merge(int low, int mid, int high) {
    int i, j, k;
    int n1, n2;
    int L[high - low + 1];

    n1 = mid - low + 1;
    n2 = high - mid;

    for (i = 0; i < n1; i++)
        L[i] = A[low + i];

    for (j = 0; j < n2; j++)
        A[low + n1 + j] = B[mid + 1 + j];

    i = 0;
    j = 0;
    k = low;

    while (i < n1 && j < n2) {
        if (L[i] <= A[k + j]) {
            C[k++] = L[i++];
        } else {
            C[k++] = A[k + j++];
        }
    }

    while (i < n1) {
        C[k++] = L[i++];
    }

    while (j < n2) {
        C[k++] = A[k + j++];
    }

    for (i = low; i <= high; i++) {
        A[i] = C[i - low];
    }
}

void mergeSort(int low, int high) {
    if (low < high) {
        int mid = low + (high - low) / 2;

        mergeSort(low, mid);
        mergeSort(mid + 1, high);

        merge(low, mid, high);
    }
}

void mergeThread(void* arg) {
    int thread_id = *(int*) arg;
    int start = thread_id * (MAX_SIZE / MAX_THREADS);
    int end = (thread_id + 1) * (MAX_SIZE / MAX_THREADS) - 1;

    mergeSort(start, end);
}

int main() {
    int i, n, num_threads;
    int A_size, B_size;
    double start_time, end_time;
    pthread_t threads[MAX_THREADS];

    printf("Enter the size of array A: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        A[i] = i;
    }

    printf("Enter the size of array B: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        B[i] = n - 1 - i;
    }

    num_threads = MAX_THREADS;
    A_size = MAX_SIZE / num_threads;
    B_size = MAX_SIZE / num_threads;

    start_time = clock();

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, mergeThread, (void*) &i);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    end_time = clock();

    printf("Time taken for merge sort: %lf seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}