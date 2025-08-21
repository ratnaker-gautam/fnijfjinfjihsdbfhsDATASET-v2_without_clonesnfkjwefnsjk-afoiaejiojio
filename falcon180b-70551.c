//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define RANGE 10000

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucket_sort(int arr[], int size) {
    int *buckets[MAX_SIZE];
    int num_buckets = size / RANGE + 1;
    int max_val = generate_random_number(1, size);

    for (int i = 0; i < num_buckets; i++) {
        buckets[i] = (int *)malloc(sizeof(int) * RANGE);
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = arr[i] / RANGE;
        buckets[bucket_index][arr[i] % RANGE] = arr[i];
    }

    for (int i = 0; i < num_buckets; i++) {
        int j = 0;
        while (buckets[i][j]!= 0) {
            arr[j] = buckets[i][j];
            j++;
        }
    }

    free(buckets);
}

int main() {
    int size = MAX_SIZE;
    int arr[size];

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        arr[i] = generate_random_number(1, size);
    }

    printf("Before sorting:\n");
    print_array(arr, size);

    bucket_sort(arr, size);

    printf("After sorting:\n");
    print_array(arr, size);

    return 0;
}