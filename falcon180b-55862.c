//Falcon-180B DATASET v1.0 Category: Sorting ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int arr[SIZE];

// Function to generate random integers
void generateArray() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to print array
void printArray() {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to partition array
int partition(int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

// Function to perform quicksort
void quicksort(int low, int high) {
    if (low < high) {
        int pi = partition(low, high);
        quicksort(low, pi - 1);
        quicksort(pi + 1, high);
    }
}

// Function to perform heapsort
void heapsort() {
    for (int i = SIZE / 2 - 1; i >= 0; i--) {
        heapify(i, SIZE);
    }

    for (int i = SIZE - 1; i >= 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(0, i);
    }
}

// Function to heapify a subtree rooted at index i
void heapify(int i, int n) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }

    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest!= i) {
        swap(&arr[i], &arr[largest]);
        heapify(largest, n);
    }
}

int main() {
    generateArray();
    printArray();

    quicksort(0, SIZE - 1);
    printArray();

    heapsort();
    printArray();

    return 0;
}