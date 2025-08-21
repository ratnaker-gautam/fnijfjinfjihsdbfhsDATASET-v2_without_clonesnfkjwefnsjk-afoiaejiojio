//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000

typedef struct {
    int *array;
    int size;
} Bucket;

Bucket create_bucket(int size) {
    Bucket b = {NULL, size};
    b.array = (int *)malloc(size * sizeof(int));
    return b;
}

void delete_bucket(Bucket b) {
    free(b.array);
}

void print_bucket(Bucket b) {
    for (int i = 0; i < b.size; i++) {
        printf("%d ", b.array[i]);
    }
    printf("\n");
}

void insert_into_bucket(Bucket b, int element) {
    int i = 0;
    while (i < b.size && b.array[i] < element) {
        i++;
    }
    b.array[i] = element;
}

void bucket_sort(int *array, int size) {
    Bucket *buckets = (Bucket *)malloc(size * sizeof(Bucket));
    for (int i = 0; i < size; i++) {
        buckets[i] = create_bucket(size);
    }

    for (int i = 0; i < size; i++) {
        insert_into_bucket(buckets[array[i] % size], array[i]);
    }

    int index = 0;
    for (int i = 0; i < size; i++) {
        print_bucket(buckets[i]);
        while (buckets[i].size > 0) {
            array[index++] = buckets[i].array[0];
            delete_bucket(buckets[i]);
        }
    }

    free(buckets);
}

int main() {
    int size = 10;
    int array[MAX_SIZE];

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    bucket_sort(array, size);

    printf("After sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}