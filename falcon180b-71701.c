//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000
#define BUCKET_SIZE 10

void generate_random_integers(int arr[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
}

void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucket_sort(int arr[], int n) {
    int *buckets[BUCKET_SIZE];
    int bucket_count[BUCKET_SIZE] = {0};

    for (int i = 0; i < BUCKET_SIZE; i++) {
        buckets[i] = (int *)malloc(MAX_SIZE * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        int bucket_index = arr[i] / BUCKET_SIZE;
        buckets[bucket_index][bucket_count[bucket_index]++] = arr[i];
    }

    int j = 0;
    for (int i = 0; i < BUCKET_SIZE; i++) {
        for (int k = 0; k < bucket_count[i]; k++) {
            arr[j++] = buckets[i][k];
        }
    }

    for (int i = 0; i < BUCKET_SIZE; i++) {
        free(buckets[i]);
    }
}

int main() {
    int n = 100000;
    int arr[n];

    generate_random_integers(arr, n);
    printf("Before sorting:\n");
    print_array(arr, n);

    clock_t start = clock();
    bucket_sort(arr, n);
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("After sorting:\n");
    print_array(arr, n);
    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}