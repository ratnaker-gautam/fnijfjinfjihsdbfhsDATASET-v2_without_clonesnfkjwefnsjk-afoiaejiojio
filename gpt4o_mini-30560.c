//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int* array;
    int left;
    int right;
} ThreadData;

// Function to merge two subarrays
void merge(int* array, int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int* L = (int*)malloc(n1 * sizeof(int));
    int* R = (int*)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = array[left + i];
    for (j = 0; j < n2; j++)
        R[j] = array[mid + 1 + j];

    i = 0; // Initial index of first subarray
    j = 0; // Initial index of second subarray
    k = left; // Initial index of merged subarray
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

// Function for sorting using merge sort
void* thread_sort(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int left = data->left;
    int right = data->right;
    if (left < right) {
        int mid = left + (right - left) / 2;

        ThreadData leftData = {data->array, left, mid};
        ThreadData rightData = {data->array, mid + 1, right};

        pthread_t left_thread, right_thread;
        pthread_create(&left_thread, NULL, thread_sort, &leftData);
        pthread_create(&right_thread, NULL, thread_sort, &rightData);

        pthread_join(left_thread, NULL);
        pthread_join(right_thread, NULL);

        merge(data->array, left, mid, right);
    }
    return NULL;
}

// Function to print the array
void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Main function to execute the sorting
int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];

    // Fill the array with random integers
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000; // Random values between 0 and 999
    }

    printf("Original array:\n");
    print_array(array, ARRAY_SIZE);

    ThreadData data = {array, 0, ARRAY_SIZE - 1};
    pthread_t main_thread;
    
    // Create the main sorting thread
    pthread_create(&main_thread, NULL, thread_sort, &data);
    pthread_join(main_thread, NULL);

    printf("Sorted array:\n");
    print_array(array, ARRAY_SIZE);

    return 0;
}