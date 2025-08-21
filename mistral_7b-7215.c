//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>

#define MAX_SIZE 1000
#define NUM_BUCKETS 25

typedef struct {
    int capacity;
    int *data;
} Bucket;

void initBucket(Bucket *bucket) {
    bucket->capacity = NUM_BUCKETS;
    bucket->data = (int*) calloc(bucket->capacity, sizeof(int));
    if (bucket->data == NULL) {
        printf("Error: Could not allocate memory for bucket!\n");
        exit(EXIT_FAILURE);
    }
}

void destroyBucket(Bucket *bucket) {
    free(bucket->data);
}

void printBucket(const char *name, const Bucket *bucket) {
    printf("%s: ", name);
    for (int i = 0; i < bucket->capacity; ++i) {
        if (i > 0) printf(" %d", bucket->data[i]);
        else printf("%d", bucket->data[i]);
    }
    printf("\n");
}

int getBucketIndex(int value) {
    int index = (value % NUM_BUCKETS) * 2;
    if (value < 0) index -= NUM_BUCKETS;
    return index;
}

void sillySort(int arr[], int n) {
    printf("Hey there, let's sort this array using SillySort!\n");
    printf("First, we'll create %d buckets.\n", NUM_BUCKETS);

    Bucket *buckets = (Bucket*) calloc(NUM_BUCKETS, sizeof(Bucket));
    if (buckets == NULL) {
        printf("Error: Could not allocate memory for buckets!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_BUCKETS; ++i) {
        initBucket(&buckets[i]);
        printf("Bucket %d initialized!\n", i);
    }

    printf("Now, let's distribute the elements into buckets!\n");
    for (int i = 0; i < n; ++i) {
        int index = getBucketIndex(arr[i]);
        buckets[index].data[buckets[index].capacity++] = arr[i];
    }

    printf("All elements have been distributed into buckets!\n");
    int counter = 0;
    for (int i = 0; i < NUM_BUCKETS; ++i) {
        int j = 0;
        for (; j < buckets[i].capacity - 1; ++j) {
            if (buckets[i].data[j] > buckets[i].data[j + 1]) {
                int temp = buckets[i].data[j];
                buckets[i].data[j] = buckets[i].data[j + 1];
                buckets[i].data[j + 1] = temp;
                ++counter;
            }
        }
    }

    printf("Elements have been sorted within buckets!\n");

    int result[MAX_SIZE];
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; ++i) {
        for (int j = 0; j < buckets[i].capacity; ++j) {
            result[index++] = buckets[i].data[j];
        }
    }

    destroyBucket(&buckets[0]);
    for (int i = 1; i < NUM_BUCKETS; ++i) {
        destroyBucket(&buckets[i]);
    }
    free(buckets);

    printf("All righty then, array has been sorted!\n");
    printf("SillySort sorted %d elements in %d comparisons!\n", n, counter);

    for (int i = 0; i < n; ++i) {
        arr[i] = result[i];
    }
}

int main(void) {
    srand(time(NULL));
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; ++i) {
        arr[i] = rand() % 100;
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Before sorting: \n");
    for (int i = 0; i < n; ++i) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    sillySort(arr, n);

    printf("After sorting: \n");
    for (int i = 0; i < n; ++i) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    return EXIT_SUCCESS;
}