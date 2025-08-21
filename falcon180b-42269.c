//Falcon-180B DATASET v1.0 Category: Sorting ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX 10

// Global variables
int arr[MAX];
int num_threads;

// Function prototypes
void *runner(void *param);
void merge(int arr[], int left, int mid, int right);
void merge_sort(int arr[], int left, int right);

// Merge function for merge sort
void merge(int arr[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = 0;
    int temp_arr[right - left + 1];

    // Copy data to temp arrays
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp_arr[k++] = arr[i++];
        } else {
            temp_arr[k++] = arr[j++];
        }
    }

    // Copy remaining elements of left subarray, if any
    while (i <= mid) {
        temp_arr[k++] = arr[i++];
    }

    // Copy remaining elements of right subarray, if any
    while (j <= right) {
        temp_arr[k++] = arr[j++];
    }

    // Copy temp array back to original array
    for (i = left; i <= right; i++) {
        arr[i] = temp_arr[i - left];
    }
}

// Merge sort function
void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        // Find middle point
        int mid = left + (right - left) / 2;

        // Sort first and second halves
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);

        // Merge the sorted halves
        merge(arr, left, mid, right);
    }
}

// Runner function for each thread
void *runner(void *param) {
    int thread_id = *(int *) param;
    int start_index = thread_id * (MAX / num_threads);
    int end_index = (thread_id + 1) * (MAX / num_threads) - 1;

    // Sort assigned range
    merge_sort(arr, start_index, end_index);

    return NULL;
}

int main() {
    int i;

    // Initialize random numbers
    srand(time(NULL));
    for (i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
    }

    // Get number of threads from user
    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    // Create threads
    pthread_t threads[num_threads];
    int thread_ids[num_threads];
    for (i = 0; i < num_threads; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, runner, &thread_ids[i]);
    }

    // Join threads
    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}