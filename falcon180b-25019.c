//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int *create_array(int size) {
    int *arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000000;
    }
    return arr;
}

int *bucket_sort(int *arr, int size) {
    int max_val = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    int bucket_size = max_val / size;
    int **buckets = (int **)malloc(size * sizeof(int *));
    for (int i = 0; i < size; i++) {
        buckets[i] = (int *)malloc(bucket_size * sizeof(int));
    }
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucket_size; j++) {
            buckets[i][j] = 0;
        }
    }
    for (int i = 0; i < size; i++) {
        int bucket_index = arr[i] / bucket_size;
        buckets[bucket_index][arr[i] % bucket_size]++;
    }
    int *sorted_arr = (int *)malloc(size * sizeof(int));
    int sorted_index = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucket_size; j++) {
            if (buckets[i][j] > 0) {
                sorted_arr[sorted_index] = i * bucket_size + j;
                sorted_index++;
                buckets[i][j]--;
            }
        }
    }
    free(arr);
    for (int i = 0; i < size; i++) {
        free(buckets[i]);
    }
    free(buckets);
    return sorted_arr;
}

int main() {
    srand(time(NULL));
    int size = MAX_SIZE;
    int *arr = create_array(size);
    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    int *sorted_arr = bucket_sort(arr, size);
    printf("After sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", sorted_arr[i]);
    }
    printf("\n");
    free(sorted_arr);
    return 0;
}