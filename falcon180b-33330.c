//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100000
#define MAX_RANGE 10000
#define BUCKET_SIZE 10

void generate_array(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_RANGE;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bucket_sort(int arr[], int size) {
    int bucket[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        bucket[i] = 0;
    }

    for (int i = 0; i < size; i++) {
        int index = arr[i] / BUCKET_SIZE;
        bucket[index]++;
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < bucket[i]; j++) {
            int index = i * BUCKET_SIZE + j * BUCKET_SIZE;
            arr[index] = i * BUCKET_SIZE;
            j++;
        }
    }
}

int main() {
    int arr[MAX_SIZE];
    int size = MAX_SIZE;

    generate_array(arr, size);
    printf("Before Sorting:\n");
    print_array(arr, size);

    bucket_sort(arr, size);
    printf("After Sorting:\n");
    print_array(arr, size);

    return 0;
}