//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MIN_VALUE 0
#define MAX_VALUE 1000000
#define BUCKET_SIZE 10
#define NUM_BUCKETS (MAX_VALUE - MIN_VALUE) / BUCKET_SIZE + 1

void init_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int get_bucket(int value) {
    return (value - MIN_VALUE) / BUCKET_SIZE;
}

void bucket_sort(int arr[], int size) {
    int *buckets[NUM_BUCKETS];
    for (int i = 0; i < NUM_BUCKETS; i++) {
        buckets[i] = (int *)malloc(BUCKET_SIZE * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = get_bucket(arr[i]);
        int *bucket = buckets[bucket_index];
        int j = 0;
        while (j < BUCKET_SIZE && bucket[j]!= 0) {
            j++;
        }
        bucket[j] = arr[i];
    }

    int sorted_index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        int *bucket = buckets[i];
        for (int j = 0; j < BUCKET_SIZE; j++) {
            if (bucket[j]!= 0) {
                arr[sorted_index++] = bucket[j];
            }
        }
    }

    for (int i = 0; i < NUM_BUCKETS; i++) {
        free(buckets[i]);
    }
}

int main() {
    srand(time(NULL));
    int size = MAX_SIZE;
    int arr[MAX_SIZE];
    init_array(arr, size);
    printf("Before sorting:\n");
    print_array(arr, size);
    bucket_sort(arr, size);
    printf("After sorting:\n");
    print_array(arr, size);
    return 0;
}