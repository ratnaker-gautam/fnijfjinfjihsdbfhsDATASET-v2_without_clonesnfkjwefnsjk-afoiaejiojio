//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void generate_random_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_SIZE;
    }
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bucket_sort(int arr[], int size) {
    int max = arr[0];
    int min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    int range = max - min + 1;
    int bucket_size = range / size;
    int* buckets = (int*) malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        buckets[i] = 0;
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = (arr[i] - min) / bucket_size;
        buckets[bucket_index]++;
    }

    int index = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            arr[index++] = min + i * bucket_size;
        }
    }

    free(buckets);
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    int arr[MAX_SIZE];

    generate_random_array(arr, size);

    printf("Before sorting:\n");
    print_array(arr, size);

    bucket_sort(arr, size);

    printf("After sorting:\n");
    print_array(arr, size);

    return 0;
}