//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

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
    int *buckets = (int *)malloc(MAX_SIZE * sizeof(int));
    memset(buckets, 0, MAX_SIZE * sizeof(int));

    for (int i = 0; i < size; i++) {
        buckets[arr[i] / 1000]++;
    }

    int index = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < buckets[i]; j++) {
            arr[index++] = i * 1000 + (j * 10);
        }
    }

    free(buckets);
}

int main() {
    int size = MAX_SIZE;
    int arr[MAX_SIZE];

    generate_random_array(arr, size);
    printf("Unsorted array:\n");
    print_array(arr, size);

    bucket_sort(arr, size);
    printf("Sorted array:\n");
    print_array(arr, size);

    return 0;
}