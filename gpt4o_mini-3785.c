//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKET_SIZE 10

// Structure to hold individual buckets
typedef struct Bucket {
    int *array;
    int count;
} Bucket;

// Function to create buckets
Bucket* create_buckets(int size) {
    Bucket *buckets = malloc(size * sizeof(Bucket));
    for (int i = 0; i < size; i++) {
        buckets[i].array = malloc(BUCKET_SIZE * sizeof(int));
        buckets[i].count = 0;
    }
    return buckets;
}

// Function to free the memory allocated for buckets
void free_buckets(Bucket *buckets, int size) {
    for (int i = 0; i < size; i++) {
        free(buckets[i].array);
    }
    free(buckets);
}

// Function to get the index of the bucket
int bucket_index(int value, int max_value, int bucket_count) {
    return (value * bucket_count) / (max_value + 1);
}

// Function to perform insertion sort on a bucket
void insertion_sort(int *array, int n) {
    for (int i = 1; i < n; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

// Function to perform bucket sort
void bucket_sort(int *arr, int n) {
    if (n <= 0) return;

    // Find the maximum value to calculate the bucket index range
    int max_value = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max_value) {
            max_value = arr[i];
        }
    }

    // Create buckets
    int bucket_count = (max_value / BUCKET_SIZE) + 1;
    Bucket *buckets = create_buckets(bucket_count);

    // Distributing the array elements into buckets
    for (int i = 0; i < n; i++) {
        int index = bucket_index(arr[i], max_value, bucket_count);
        buckets[index].array[buckets[index].count++] = arr[i];
    }

    // Sort individual buckets and merge
    int index = 0;
    for (int i = 0; i < bucket_count; i++) {
        if (buckets[i].count > 0) {
            insertion_sort(buckets[i].array, buckets[i].count);
            memcpy(arr + index, buckets[i].array, buckets[i].count * sizeof(int));
            index += buckets[i].count;
        }
    }

    // Free allocated memory
    free_buckets(buckets, bucket_count);
}

// Function to print the array
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Main function to demonstrate bucket sort
int main() {
    int arr[] = {42, 32, 24, 65, 43, 23, 66, 40, 57, 2, 91, 3, 92, 12, 99, 1, 50};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    print_array(arr, n);

    bucket_sort(arr, n);

    printf("Sorted array: ");
    print_array(arr, n);

    return 0;
}