//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define MAX_VALUE 1000000

typedef struct {
    int value;
    int index;
} Data;

void createData(Data *data, int size) {
    for (int i = 0; i < size; i++) {
        data[i].value = rand() % MAX_VALUE;
        data[i].index = i;
    }
}

void swap(Data *a, Data *b) {
    Data temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void *a, const void *b) {
    Data *dataA = (Data *)a;
    Data *dataB = (Data *)b;
    return dataA->value - dataB->value;
}

void bucketSort(Data *data, int size) {
    int *bucket = (int *)malloc(MAX_VALUE * sizeof(int));
    for (int i = 0; i < MAX_VALUE; i++) {
        bucket[i] = 0;
    }

    for (int i = 0; i < size; i++) {
        bucket[data[i].value]++;
    }

    for (int i = 1; i < MAX_VALUE; i++) {
        bucket[i] += bucket[i - 1];
    }

    for (int i = size - 1; i >= 0; i--) {
        data[bucket[data[i].value] - 1] = data[i];
        bucket[data[i].value]--;
    }

    free(bucket);
}

int main() {
    srand(time(NULL));

    Data data[MAX_SIZE];
    int size = MAX_SIZE;

    createData(data, size);

    printf("Before sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i].value);
    }
    printf("\n");

    bucketSort(data, size);

    printf("After sorting:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i].value);
    }
    printf("\n");

    return 0;
}