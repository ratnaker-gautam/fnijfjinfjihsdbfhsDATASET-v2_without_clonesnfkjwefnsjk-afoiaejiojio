//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Configuration options
#define SORT_ORDER   1    // 0: ascending, 1: descending, 2: random
#define SORT_ALGORITHM 3    // 0: bubble sort, 1: selection sort, 2: insertion sort
#define SORT_SIZE   10   // size of the array to be sorted

// Function to get the current time
time_t get_current_time() {
    return time(NULL);
}

// Function to print the sorting statistics
void print_stats(int *arr, int n, int start, int end) {
    printf("Sorting statistics:\n");
    printf("  Start time: %s\n", ctime(get_current_time()));
    printf("  End time: %s\n", ctime(get_current_time()));
    printf("  Elapsed time: %ld seconds\n", end - start);
    printf("  Number of comparisons: %d\n", n * (n - 1) / 2);
    printf("  Number of swaps: %d\n", n * (n - 1) / 2);
}

// Function to sort the array using the selected algorithm
void sort_array(int *arr, int n) {
    int i, j, min, max;

    switch (SORT_ALGORITHM) {
        case 0: // Bubble sort
            for (i = 0; i < n - 1; i++) {
                for (j = 0; j < n - i - 1; j++) {
                    if (arr[j] > arr[j + 1]) {
                        min = arr[j];
                        max = arr[j + 1];
                        arr[j] = max;
                        arr[j + 1] = min;
                    }
                }
            }
            break;
        case 1: // Selection sort
            for (i = 0; i < n - 1; i++) {
                min = arr[i];
                j = i + 1;
                while (j < n && arr[j] > min) {
                    j++;
                }
                if (j < n) {
                    arr[i] = arr[j];
                }
            }
            break;
        case 2: // Insertion sort
            for (i = 1; i < n; i++) {
                int j = i - 1;
                while (j >= 0 && arr[j] > arr[i]) {
                    arr[j + 1] = arr[j];
                    j--;
                }
                arr[j + 1] = arr[i];
            }
            break;
        default:
            printf("Invalid sorting algorithm selected\n");
            return;
    }
}

int main() {
    int i, n, start, end;

    // Get the size of the array to be sorted
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    // Create an array of integers
    int *arr = malloc(n * sizeof(int));

    // Initialize the array with random numbers
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Get the current time
    start = get_current_time();

    // Sort the array using the selected algorithm
    switch (SORT_ORDER) {
        case 0: // Ascending order
            sort_array(arr, n);
            break;
        case 1: // Descending order
            sort_array(arr, n);
            break;
        case 2: // Random order
            for (i = 0; i < n; i++) {
                arr[i] = rand() % 100;
            }
            break;
        default:
            printf("Invalid sorting order selected\n");
            return;
    }

    // Get the current time
    end = get_current_time();

    // Print the sorting statistics
    print_stats(arr, n, start, end);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}