//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

int *generate_array(int size) {
    int *arr = (int *) malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Error: Could not allocate memory\n");
        exit(1);
    }

    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_SIZE;
    }

    return arr;
}

void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucket_sort(int *arr, int size, int bucket_size) {
    int *buckets = (int *) malloc(bucket_size * sizeof(int));
    if (buckets == NULL) {
        printf("Error: Could not allocate memory\n");
        exit(1);
    }

    for (int i = 0; i < bucket_size; i++) {
        buckets[i] = 0;
    }

    for (int i = 0; i < size; i++) {
        int index = arr[i] / bucket_size;
        buckets[index]++;
    }

    for (int i = 0; i < bucket_size; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            int index = i * bucket_size + j;
            if (index < size) {
                int temp = arr[index];
                arr[index] = arr[i * bucket_size + buckets[i] - 1];
                arr[i * bucket_size + buckets[i] - 1] = temp;
            }
        }
    }
}

int main() {
    int size = MAX_SIZE;
    int bucket_size = 10;

    int *arr = generate_array(size);
    print_array(arr, size);

    bucket_sort(arr, size, bucket_size);
    printf("Sorted array:\n");
    print_array(arr, size);

    free(arr);
    return 0;
}