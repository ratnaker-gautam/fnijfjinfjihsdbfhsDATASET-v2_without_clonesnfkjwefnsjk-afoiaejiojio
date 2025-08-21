//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

void generate_array(int arr[], int size) {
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
    int bucket_size = MAX_SIZE / size;
    int *buckets[size];

    for (int i = 0; i < size; i++) {
        buckets[i] = malloc(MAX_SIZE * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (arr[j] >= i * bucket_size && arr[j] < (i + 1) * bucket_size) {
                int k = arr[j] % bucket_size;
                buckets[i][k] = arr[j];
            }
        }
    }

    int index = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (buckets[i][j]!= -1) {
                arr[index++] = buckets[i][j];
            }
        }
    }

    for (int i = 0; i < size; i++) {
        free(buckets[i]);
    }
}

int main() {
    int arr[MAX_SIZE];
    int size = MAX_SIZE;

    generate_array(arr, size);
    print_array(arr, size);

    bucket_sort(arr, size);
    print_array(arr, size);

    return 0;
}