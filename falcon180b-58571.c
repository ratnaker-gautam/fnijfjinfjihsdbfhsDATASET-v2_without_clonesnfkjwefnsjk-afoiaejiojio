//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 100000000

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr = {
       .data = (int *)malloc(size * sizeof(int)),
       .size = size
    };

    if (arr.data == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }

    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % MAX_SIZE;
    }

    return arr;
}

void destroy_array(Array *arr) {
    free(arr->data);
    arr->data = NULL;
    arr->size = 0;
}

void merge_sort(Array *arr) {
    if (arr->size <= 1) {
        return;
    }

    int mid = arr->size / 2;

    Array left = create_array(mid);
    Array right = create_array(arr->size - mid);

    for (int i = 0; i < mid; i++) {
        left.data[i] = arr->data[i];
    }

    for (int i = mid; i < arr->size; i++) {
        right.data[i - mid] = arr->data[i];
    }

    merge_sort(&left);
    merge_sort(&right);

    int i = 0, j = 0, k = 0;

    while (i < mid && j < right.size) {
        if (left.data[i] <= right.data[j]) {
            arr->data[k++] = left.data[i++];
        } else {
            arr->data[k++] = right.data[j++];
        }
    }

    while (i < mid) {
        arr->data[k++] = left.data[i++];
    }

    while (j < right.size) {
        arr->data[k++] = right.data[j++];
    }

    destroy_array(&left);
    destroy_array(&right);
}

int main(int argc, char **argv) {
    srand(time(NULL));

    Array arr = create_array(MAX_SIZE);

    printf("Before sorting:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    merge_sort(&arr);

    printf("After sorting:\n");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    destroy_array(&arr);

    return 0;
}