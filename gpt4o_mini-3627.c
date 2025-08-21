//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define MAX_ARRAY_SIZE 1000000
#define NUM_THREADS 4

typedef struct {
    int *array;
    int start;
    int end;
} SortTask;

void merge(int *array, int start, int mid, int end) {
    int left_size = mid - start + 1;
    int right_size = end - mid;

    int *left = (int *)malloc(left_size * sizeof(int));
    int *right = (int *)malloc(right_size * sizeof(int));

    for (int i = 0; i < left_size; i++)
        left[i] = array[start + i];
    for (int j = 0; j < right_size; j++)
        right[j] = array[mid + 1 + j];

    int i = 0, j = 0, k = start;
    while (i < left_size && j < right_size) {
        if (left[i] <= right[j]) {
            array[k++] = left[i++];
        } else {
            array[k++] = right[j++];
        }
    }

    while (i < left_size) {
        array[k++] = left[i++];
    }
    while (j < right_size) {
        array[k++] = right[j++];
    }

    free(left);
    free(right);
}

void *merge_sort(void *arg) {
    SortTask *task = (SortTask *)arg;
    int *array = task->array;
    int start = task->start;
    int end = task->end;

    if (start < end) {
        int mid = start + (end - start) / 2;

        SortTask left_task = {array, start, mid};
        SortTask right_task = {array, mid + 1, end};

        merge_sort((void *)&left_task);
        merge_sort((void *)&right_task);
        merge(array, start, mid, end);
    }
    pthread_exit(NULL);
}

void fill_array_random(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 10000; // random numbers between 0 and 9999
    }
}

void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int *array = (int *)malloc(MAX_ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return -1;
    }

    fill_array_random(array, MAX_ARRAY_SIZE);
    
    pthread_t threads[NUM_THREADS];
    SortTask tasks[NUM_THREADS];

    clock_t start = clock();

    // Dividing array into equal parts for each thread
    for (int i = 0; i < NUM_THREADS; i++) {
        tasks[i].array = array;
        tasks[i].start = i * (MAX_ARRAY_SIZE / NUM_THREADS);
        tasks[i].end = (i + 1) * (MAX_ARRAY_SIZE / NUM_THREADS) - 1;
        if (i == NUM_THREADS - 1) {
            tasks[i].end = MAX_ARRAY_SIZE - 1;
        }
        pthread_create(&threads[i], NULL, merge_sort, (void *)&tasks[i]);
    }

    // Joining threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Final merge after threads have completed their work
    int mid = (MAX_ARRAY_SIZE / 2);
    merge(array, 0, mid, MAX_ARRAY_SIZE - 1);

    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    // Uncomment to print the sorted array
    // print_array(array, MAX_ARRAY_SIZE);
    
    printf("Array sorted in: %f seconds\n", time_spent);

    free(array);
    return 0;
}