//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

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
    int max_val = arr[0], min_val = arr[0];
    for (int i = 0; i < size; i++) {
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
        if (arr[i] < min_val) {
            min_val = arr[i];
        }
    }

    int range = max_val - min_val + 1;
    int bucket_size = range / size;

    int *buckets[size];
    for (int i = 0; i < size; i++) {
        buckets[i] = (int *)malloc(bucket_size * sizeof(int));
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucket_size; j++) {
            buckets[i][j] = 0;
        }
    }

    for (int i = 0; i < size; i++) {
        int bucket_num = (arr[i] - min_val) / bucket_size;
        buckets[bucket_num][arr[i] - min_val % bucket_size]++;
    }

    int index = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < bucket_size; j++) {
            while (buckets[i][j]-- > 0) {
                arr[index++] = min_val + j * bucket_size + i * bucket_size;
            }
        }
    }
}

int main() {
    int size = MAX_SIZE;
    int arr[size];

    generate_array(arr, size);
    print_array(arr, size);

    bucket_sort(arr, size);
    printf("Sorted array: ");
    print_array(arr, size);

    return 0;
}