//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    int *buckets[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        buckets[i] = (int *) malloc(sizeof(int) * size);
    }

    for (int i = 0; i < size; i++) {
        int bucket_index = arr[i] / (MAX_SIZE / size);
        int *bucket = buckets[bucket_index];
        int j = 0;
        while (j < size && bucket[j]) {
            j++;
        }
        bucket[j] = arr[i];
    }

    int index = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        int *bucket = buckets[i];
        for (int j = 0; j < size && bucket[j]; j++) {
            arr[index++] = bucket[j];
        }
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        free(buckets[i]);
    }
}

int main() {
    int size = 50;
    int arr[size];

    generate_random_array(arr, size);
    printf("Unsorted Array:\n");
    print_array(arr, size);

    bucket_sort(arr, size);
    printf("Sorted Array:\n");
    print_array(arr, size);

    return 0;
}