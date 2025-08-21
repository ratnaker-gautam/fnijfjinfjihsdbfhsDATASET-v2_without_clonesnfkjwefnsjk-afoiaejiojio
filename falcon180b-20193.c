//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

typedef struct {
    int size;
    int *data;
} array;

void create_array(array *arr, int size) {
    arr->size = size;
    arr->data = (int *)malloc(sizeof(int) * size);
}

void destroy_array(array *arr) {
    free(arr->data);
}

void print_array(array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void add_arrays(array *arr1, array *arr2, array *result) {
    for (int i = 0; i < arr1->size; i++) {
        result->data[i] = arr1->data[i] + arr2->data[i];
    }
}

int main() {
    array arr1, arr2, result;
    int size;

    printf("Enter the size of the arrays: ");
    scanf("%d", &size);

    create_array(&arr1, size);
    create_array(&arr2, size);
    create_array(&result, size);

    printf("Enter the elements of the first array:\n");
    for (int i = 0; i < size; i++) {
        scanf("%d", &arr1.data[i]);
    }

    printf("Enter the elements of the second array:\n");
    for (int i = 0; i < size; i++) {
        scanf("%d", &arr2.data[i]);
    }

    add_arrays(&arr1, &arr2, &result);

    printf("The sum of the arrays is:\n");
    print_array(&result);

    destroy_array(&arr1);
    destroy_array(&arr2);
    destroy_array(&result);

    return 0;
}