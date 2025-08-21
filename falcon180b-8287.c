//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000 // Maximum size of the array
#define RANGE 100000 // Range of the values in the array

// Function to generate a random number within the given range
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the contents of the array
void print_array(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bucket sort on the given array
void bucket_sort(int *arr, int n) {
    // Calculate the number of buckets
    int num_buckets = ceil(RANGE / (double)n);

    // Create an array of empty buckets
    int *buckets[num_buckets];
    for (int i = 0; i < num_buckets; i++) {
        buckets[i] = malloc(n * sizeof(int));
    }

    // Place each element in its corresponding bucket
    for (int i = 0; i < n; i++) {
        int bucket_index = arr[i] / RANGE;
        int bucket_offset = arr[i] % RANGE;
        buckets[bucket_index][bucket_offset] = arr[i];
    }

    // Concatenate the sorted buckets back into the original array
    int index = 0;
    for (int i = 0; i < num_buckets; i++) {
        for (int j = 0; j < n; j++) {
            arr[index++] = buckets[i][j];
        }
    }

    // Free the memory allocated for the buckets
    for (int i = 0; i < num_buckets; i++) {
        free(buckets[i]);
    }
}

// Function to generate a random array of integers within the given range
void generate_random_array(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand_int(1, RANGE);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    // Generate a random array of integers within the given range
    int arr[MAX_SIZE];
    int n = rand() % MAX_SIZE + 1;
    generate_random_array(arr, n);

    // Print the unsorted array
    printf("Unsorted array:\n");
    print_array(arr, n);

    // Sort the array using bucket sort
    bucket_sort(arr, n);

    // Print the sorted array
    printf("Sorted array:\n");
    print_array(arr, n);

    return 0;
}