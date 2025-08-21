//Falcon-180B DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100

void *my_malloc(size_t size) {
    if(size == 0) {
        printf("Error: Cannot allocate 0 bytes.\n");
        exit(1);
    }
    void *ptr = malloc(size);
    if(ptr == NULL) {
        printf("Error: Out of memory.\n");
        exit(1);
    }
    return ptr;
}

void my_free(void *ptr) {
    if(ptr == NULL) {
        printf("Error: Freeing NULL pointer.\n");
        exit(1);
    }
    free(ptr);
}

int main() {
    int *arr1 = (int*)my_malloc(sizeof(int) * SIZE);
    int *arr2 = (int*)my_malloc(sizeof(int) * SIZE);
    int *arr3 = (int*)my_malloc(sizeof(int) * SIZE);

    for(int i = 0; i < SIZE; i++) {
        arr1[i] = i;
        arr2[i] = 2 * i;
        arr3[i] = 3 * i;
    }

    printf("Before recursion:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    my_recursive_swap(arr1, arr2);

    printf("After recursion:\n");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    my_free(arr1);
    my_free(arr2);
    my_free(arr3);

    return 0;
}

void my_recursive_swap(void **a, void **b) {
    if(*a == NULL || *b == NULL) {
        printf("Error: Cannot swap NULL pointers.\n");
        exit(1);
    }
    if(*a == *b) {
        return;
    }
    void *temp = *a;
    *a = *b;
    *b = temp;
    my_recursive_swap(a, b);
}