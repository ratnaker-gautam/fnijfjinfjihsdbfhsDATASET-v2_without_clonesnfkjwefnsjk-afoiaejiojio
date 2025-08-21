//Falcon2-11B DATASET v1.0 Category: Benchmarking ; Style: thoughtful
#include <stdio.h>
#include <time.h>

// Bubble sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap elements
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Insertion sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    int n = 1000;
    int arr[n];

    // Generate random array
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }

    // Start timer
    clock_t start = clock();

    // Bubble sort
    bubbleSort(arr, n);

    // Stop timer
    clock_t end = clock();

    // Calculate execution time
    double time_bubble = (double)(end - start) / CLOCKS_PER_SEC;

    // Start timer
    start = clock();

    // Insertion sort
    insertionSort(arr, n);

    // Stop timer
    end = clock();

    // Calculate execution time
    double time_insertion = (double)(end - start) / CLOCKS_PER_SEC;

    // Print results
    printf("Bubble sort execution time: %f seconds\n", time_bubble);
    printf("Insertion sort execution time: %f seconds\n", time_insertion);

    return 0;
}