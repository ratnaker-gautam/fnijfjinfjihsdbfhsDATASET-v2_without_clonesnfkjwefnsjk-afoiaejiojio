//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void reverse_array(int *arr, size_t size) {
    size_t i = 0, j = size - 1;

    while (i < j) {
        swap(&arr[i], &arr[j]);
        i++;
        j--;
    }
}

void print_array(const char *name, int *arr, size_t size) {
    printf("%s: ", name);
    for (size_t i = 0; i < size; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int arr[10];
    int seed = (unsigned int)time(NULL);

    srand(seed);

    for (size_t i = 0; i < 10; ++i) {
        arr[i] = rand() % 100;
    }

    printf("Original array:\n");
    print_array("Original", arr, 10);

    reverse_array(arr, 10);

    printf("Reversed array:\n");
    print_array("Reversed", arr, 10);

    return EXIT_SUCCESS;
}