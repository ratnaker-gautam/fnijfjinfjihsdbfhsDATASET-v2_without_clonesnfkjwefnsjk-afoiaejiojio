//Falcon-180B DATASET v1.0 Category: Memory management ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

int main() {
    int *arr;
    int i, j, n;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    arr = (int *) malloc(n * sizeof(int));

    if (arr == NULL) {
        printf("Memory not allocated\n");
        return 0;
    }

    printf("Enter the elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Original array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    realloc_example(arr, n);

    printf("\nModified array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    free(arr);

    return 0;
}

void realloc_example(int *arr, int n) {
    int i, j, *new_arr;

    new_arr = (int *) malloc(n * sizeof(int));

    if (new_arr == NULL) {
        printf("Memory not allocated\n");
        return;
    }

    for (i = 0; i < n; i++) {
        new_arr[i] = arr[i] * 2;
    }

    printf("\nDoubled array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", new_arr[i]);
    }

    free(arr);
    arr = new_arr;
}