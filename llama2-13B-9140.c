//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_ARRAY_SIZE 100
#define MEDIAN_THRESHOLD 5

// Structure to store the array and its statistics
typedef struct {
    int arr[MAX_ARRAY_SIZE];
    int size;
    int median;
} stats_t;

// Function to sort the array and calculate its statistics
void sort_stats(stats_t *stats) {
    int i, j, temp;
    for (i = 0; i < stats->size - 1; i++) {
        for (j = i + 1; j < stats->size; j++) {
            if (stats->arr[i] > stats->arr[j]) {
                temp = stats->arr[i];
                stats->arr[i] = stats->arr[j];
                stats->arr[j] = temp;
            }
        }
    }
    stats->median = Partition(stats->arr, stats->size, MEDIAN_THRESHOLD);
}

// Function to partition the array around the median
int Partition(int arr[], int size, int threshold) {
    int pivot, i, j, temp;
    pivot = arr[size / 2];
    i = 0;
    j = size - 1;
    while (i < j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }
        if (i < j) {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    return arr[i];
}

// Function to print the sorted array and its statistics
void print_stats(stats_t *stats) {
    int i;
    for (i = 0; i < stats->size; i++) {
        printf("%d ", stats->arr[i]);
    }
    printf("\n");
    printf("Median: %d\n", stats->median);
}

int main() {
    int i, size, threshold;
    stats_t stats;

    // Generate a random array of integers
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        stats.arr[i] = (int)(rand() % 100) + 1;
    }
    stats.size = MAX_ARRAY_SIZE;

    // Sort the array and calculate its statistics
    sort_stats(&stats);

    // Print the sorted array and its statistics
    print_stats(&stats);

    return 0;
}