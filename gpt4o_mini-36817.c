//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void quickSort(int arr[], int low, int high);
int partition(int arr[], int low, int high);
double calculateMean(int arr[], int n);
double calculateMedian(int arr[], int n);
void printArray(int arr[], int size);
void generateRandomArray(int arr[], int size);

int main() {
    int size = 100; // Size of the array
    int arr[size];

    // Generate a random array
    generateRandomArray(arr, size);
    
    printf("Original Array:\n");
    printArray(arr, size);

    // Start time measurement
    clock_t start = clock();
    
    // Sort the array using Quick Sort
    quickSort(arr, 0, size - 1);
    
    // End time measurement
    clock_t end = clock();
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    // Display the sorted array
    printf("\nSorted Array:\n");
    printArray(arr, size);
    
    // Calculate mean and median
    double mean = calculateMean(arr, size);
    double median = calculateMedian(arr, size);

    // Display statistical results
    printf("\nStatistical Results:\n");
    printf("Time taken to sort: %.6f seconds\n", time_spent);
    printf("Mean: %.2f\n", mean);
    printf("Median: %.2f\n", median);

    return 0;
}

// Quick Sort implementation
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);  // Before pi
        quickSort(arr, pi + 1, high); // After pi
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high]; // pivot
    int i = (low - 1); // Index of smaller element
    for (int j = low; j <= high - 1; j++) {
        // If current element is smaller than or equal to pivot
        if (arr[j] <= pivot) {
            i++; // increment index of smaller element
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

// Function to calculate mean
double calculateMean(int arr[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

// Function to calculate median
double calculateMedian(int arr[], int n) {
    if (n % 2 == 0) {
        return (arr[n / 2 - 1] + arr[n / 2]) / 2.0; // average of the two middle elements
    } else {
        return arr[n / 2]; // middle element
    }
}

// Function to print the array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to generate a random array
void generateRandomArray(int arr[], int size) {
    srand(time(0)); // Seed random number generator
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}