//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void bubble_sort(int arr[], int n);
void quick_sort(int arr[], int low, int high);
void merge_sort(int arr[], int left, int right);
void merge(int arr[], int left, int middle, int right);
void generate_random_array(int arr[], int n);
void print_array(int arr[], int n);
void benchmark_sorting(void (*sort_func)(int[], int), int arr[], int n, const char *sort_name);

int main() {
    int n = 1000; // Size of the array
    int arr[n];

    // Generate random array
    generate_random_array(arr, n);
    
    // Benchmark different sorting algorithms
    benchmark_sorting(bubble_sort, arr, n, "Bubble Sort");
    
    generate_random_array(arr, n); // Regenerate array for fair testing
    benchmark_sorting(quick_sort, arr, n, "Quick Sort");
    
    generate_random_array(arr, n); // Regenerate array for fair testing
    benchmark_sorting(merge_sort, arr, n, "Merge Sort");
    
    return 0;
}

// Function to generate an array of random integers
void generate_random_array(int arr[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

// Function to print the array (for testing purposes)
void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Benchmarking function
void benchmark_sorting(void (*sort_func)(int[], int), int arr[], int n, const char *sort_name) {
    // Create a copy of the original array for sorting
    int *arr_copy = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        arr_copy[i] = arr[i];
    }

    clock_t start = clock();
    sort_func(arr_copy, n);
    clock_t end = clock();
    
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%s took %f seconds.\n", sort_name, time_spent);
    
    free(arr_copy);
}

// Bubble Sort implementation
void bubble_sort(int arr[], int n) {
    int temp;
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                // Swap arr[j] and arr[j+1]
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Quick Sort implementation
void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high]; // Pivot
        int i = (low - 1); // Index of smaller element
        for (int j = low; j < high; j++) {
            // If current element is smaller than or equal to pivot
            if (arr[j] <= pivot) {
                i++; // Increase index of smaller element
                // Swap arr[i] and arr[j]
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        // Swap arr[i + 1] and arr[high] (or pivot)
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        int partition_index = i + 1;
        
        // Recursively sort elements before and after partition
        quick_sort(arr, low, partition_index - 1);
        quick_sort(arr, partition_index + 1, high);
    }
}

// Merge Sort implementation
void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int middle = left + (right - left) / 2;

        // Sort first and second halves
        merge_sort(arr, left, middle);
        merge_sort(arr, middle + 1, right);

        merge(arr, left, middle, right);
    }
}

// Merge function for Merge Sort
void merge(int arr[], int left, int middle, int right) {
    int i, j, k;
    int n1 = middle - left + 1;
    int n2 = right - middle;

    // Create temporary arrays
    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    // Copy data to temp arrays
    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[middle + 1 + j];

    // Merge temp arrays
    i = 0; // Initial index of first subarray
    j = 0; // Initial index of second subarray
    k = left; // Initial index of merged subarray
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy the remaining elements of L[]
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[]
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    // Free temporary arrays
    free(L);
    free(R);
}