//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000000

typedef struct {
    int size;
    int *array;
} Bucket;

void init_bucket(Bucket *bucket, int size) {
    bucket->size = size;
    bucket->array = (int *)malloc(sizeof(int) * size);
    memset(bucket->array, 0, sizeof(int) * size);
}

void destroy_bucket(Bucket *bucket) {
    free(bucket->array);
    bucket->array = NULL;
}

void insert_bucket(Bucket *bucket, int value) {
    int index = value / bucket->size;
    bucket->array[index]++;
}

void print_bucket(Bucket *bucket) {
    for (int i = 0; i < bucket->size; i++) {
        printf("%d ", bucket->array[i]);
    }
    printf("\n");
}

void *thread_sort(void *arg) {
    Bucket *bucket = (Bucket *)arg;
    int size = bucket->size;
    int *array = bucket->array;

    for (int i = 0; i < size; i++) {
        if (array[i] > 0) {
            for (int j = 0; j < array[i]; j++) {
                printf("%d ", i * bucket->size + j);
            }
        }
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    Bucket bucket;
    init_bucket(&bucket, 10);

    for (int i = 0; i < MAX_SIZE; i++) {
        int value = rand() % MAX_VALUE;
        insert_bucket(&bucket, value);
    }

    for (int i = 0; i < bucket.size; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread_sort, &bucket);
        pthread_join(thread_id, NULL);
    }

    destroy_bucket(&bucket);

    return 0;
}