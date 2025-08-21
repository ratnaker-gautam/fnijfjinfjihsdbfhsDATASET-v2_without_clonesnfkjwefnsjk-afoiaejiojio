//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000

void generate_random_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_SIZE;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucket_sort(int arr[], int size) {
    int max_val = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }

    int bucket_size = max_val / size + 1;
    int* buckets = malloc(bucket_size * sizeof(int));

    for (int i = 0; i < size; i++) {
        int bucket_idx = arr[i] / bucket_size;
        buckets[bucket_idx]++;
    }

    int idx = 0;
    for (int i = 0; i < bucket_size; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            arr[idx++] = i * bucket_size + j;
        }
    }

    free(buckets);
}

int main() {
    int size = MAX_SIZE;
    int arr[size];

    generate_random_array(arr, size);
    printf("Original array:\n");
    print_array(arr, size);

    bucket_sort(arr, size);
    printf("Sorted array:\n");
    print_array(arr, size);

    return 0;
}