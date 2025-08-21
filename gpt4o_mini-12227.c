//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define ARRAY_SIZE 16
#define NUM_THREADS 4

int array[ARRAY_SIZE] = {38, 27, 43, 3, 9, 82, 10, 5, 12, 32, 44, 78, 34, 50, 11, 23};
int temp[ARRAY_SIZE];

typedef struct {
    int left;
    int right;
} SortTask;

void merge(int left, int mid, int right) {
    int i, j, k;
    for (i = left; i <= right; i++) {
        temp[i] = array[i];
    }

    i = left;     
    j = mid + 1; 

    for (k = left; k <= right; k++) {
        if (i > mid)
            array[k] = temp[j++];
        else if (j > right)
            array[k] = temp[i++];
        else if (temp[i] <= temp[j])
            array[k] = temp[i++];
        else
            array[k] = temp[j++];
    }
}

void* merge_sort(void* arg) {
    SortTask* task = (SortTask*)arg;
    int left = task->left;
    int right = task->right;

    if (left < right) {
        int mid = left + (right - left) / 2;

        SortTask leftTask = {left, mid};
        SortTask rightTask = {mid + 1, right};

        pthread_t leftThread, rightThread;
        
        // Create asynchronous threads for left and right halves
        pthread_create(&leftThread, NULL, merge_sort, &leftTask);
        pthread_create(&rightThread, NULL, merge_sort, &rightTask);

        // Wait for both threads to finish
        pthread_join(leftThread, NULL);
        pthread_join(rightThread, NULL);

        // Merge the sorted halves
        merge(left, mid, right);
    }
    return NULL;
}

void print_array() {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    printf("Original array:\n");
    print_array();

    SortTask initialTask = {0, ARRAY_SIZE - 1};
    pthread_t initialThread;

    // Start the asynchronous sort
    pthread_create(&initialThread, NULL, merge_sort, &initialTask);

    // Wait for the sorting thread to finish
    pthread_join(initialThread, NULL);

    printf("Sorted array:\n");
    print_array();

    return 0;
}