//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define BUCKET_SIZE 10

// Function to create buckets of specified size
void create_buckets(int* arr, int n, int bucket_size) {
    int i, j, k;
    for (i = 0; i < n; i++) {
        for (j = 0; j < bucket_size; j++) {
            if (arr[i] == 0) {
                arr[j] = 1;
                break;
            }
        }
    }
}

// Function to print an array
void print_array(int* arr, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to sort an array using bucket sort
void sort_array(int* arr, int n) {
    int i, j, k;
    int* buckets[BUCKET_SIZE];
    int min_value, max_value;

    // Create buckets of specified size
    for (i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (int*) malloc(n * sizeof(int));
    }

    // Fill buckets
    for (i = 0; i < n; i++) {
        min_value = arr[i];
        max_value = arr[i];
        for (j = i + 1; j < n; j++) {
            if (arr[j] < min_value) {
                min_value = arr[j];
            }
            if (arr[j] > max_value) {
                max_value = arr[j];
            }
        }
        for (j = 0; j < BUCKET_SIZE; j++) {
            if (buckets[j][i] == 0) {
                buckets[j][i] = min_value;
                break;
            }
        }
        for (j = 0; j < BUCKET_SIZE; j++) {
            if (buckets[j][i] == 0) {
                buckets[j][i] = max_value;
                break;
            }
        }
    }

    // Merge sorted buckets
    for (i = 0; i < BUCKET_SIZE; i++) {
        for (j = 0; j < n; j++) {
            arr[j] = buckets[i][j];
        }
    }

    // Free memory
    for (i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
}

// Function to generate random integers
void generate_random_array(int* arr, int n) {
    int i;
    srand(time(NULL));
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }
}

int main() {
    int arr[MAX_SIZE];
    int n = 100;

    // Generate random array
    generate_random_array(arr, n);

    // Print original array
    printf("Original array: \n");
    print_array(arr, n);

    // Sort array using bucket sort
    sort_array(arr, n);

    // Print sorted array
    printf("Sorted array: \n");
    print_array(arr, n);

    return 0;
}