//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000000
#define MAX_RANGE 1000000

int generate_random_number(int min, int max) {
    return (int) (rand() % (max - min + 1)) + min;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int arr[MAX_SIZE];
    int size = MAX_SIZE;

    for (int i = 0; i < size; i++) {
        arr[i] = generate_random_number(0, MAX_RANGE);
    }

    printf("Original array:\n");
    print_array(arr, size);

    int buckets[MAX_RANGE];
    memset(buckets, 0, sizeof(buckets));

    for (int i = 0; i < size; i++) {
        int bucket = arr[i] / (MAX_RANGE / size);
        buckets[bucket]++;
    }

    int max_bucket = 0;
    for (int i = 0; i < MAX_RANGE; i++) {
        if (buckets[i] > max_bucket) {
            max_bucket = buckets[i];
        }
    }

    int new_size = max_bucket * size;
    int new_arr[new_size];

    for (int i = 0; i < size; i++) {
        int bucket = arr[i] / (MAX_RANGE / size);
        int new_index = buckets[bucket]++;
        new_arr[new_index] = arr[i];
    }

    for (int i = 0; i < new_size; i++) {
        arr[i] = new_arr[i];
    }

    printf("Sorted array:\n");
    print_array(arr, new_size);

    return 0;
}