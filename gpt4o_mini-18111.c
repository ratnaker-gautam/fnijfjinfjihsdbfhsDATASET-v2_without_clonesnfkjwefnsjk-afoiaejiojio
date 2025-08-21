//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 10  // Size of the array to sort
#define MAX_THREAD_COUNT 2 // Maximum threads to use

// Structure to hold the data for each thread
typedef struct {
    int *array;
    int left;
    int right;
} ThreadData;

// Function to merge two halves of the array
void merge(int *array, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = array[left + i];
    for (j = 0; j < n2; j++)
        R[j] = array[mid + 1 + j];

    i = 0; // Initial index of first sub-array
    j = 0; // Initial index of second sub-array
    k = left; // Initial index of merged sub-array

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            array[k] = L[i];
            i++;
        } else {
            array[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        array[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        array[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

// Merge Sort function
void *mergeSort(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    int left = data->left;
    int right = data->right;
    if (left < right) {
        int mid = left + (right - left) / 2;

        // Create thread data for left and right halves
        ThreadData leftData = {data->array, left, mid};
        ThreadData rightData = {data->array, mid + 1, right};

        // Create threads
        pthread_t leftThread, rightThread;
        
        pthread_create(&leftThread, NULL, mergeSort, &leftData);
        pthread_create(&rightThread, NULL, mergeSort, &rightData);

        // Wait for both threads to complete
        pthread_join(leftThread, NULL);
        pthread_join(rightThread, NULL);

        // Merge the sorted halves
        merge(data->array, left, mid, right);
    }
    pthread_exit(NULL);
}

int main() {
    // Initialize the array with random numbers
    int array[SIZE] = {10, 7, 8, 9, 1, 5, 6, 3, 2, 4};
    printf("Original array: \n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Prepare thread data
    ThreadData data = {array, 0, SIZE - 1};

    // Start the merge sort in asynchronous style
    pthread_t sortThread;
    pthread_create(&sortThread, NULL, mergeSort, &data);
    pthread_join(sortThread, NULL); // Wait for the sort to finish

    printf("Sorted array: \n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}