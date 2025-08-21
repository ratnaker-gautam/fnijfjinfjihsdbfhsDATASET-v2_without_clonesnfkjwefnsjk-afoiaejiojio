//Falcon-180B DATASET v1.0 Category: Memory management ; Style: curious
#include <stdio.h>
#include <stdlib.h>

/* Custom memory allocation function */
void *custom_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr == NULL) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }
    return ptr;
}

/* Custom re-allocation function */
void *custom_realloc(void *ptr, size_t size) {
    void *new_ptr = realloc(ptr, size);
    if (new_ptr == NULL) {
        printf("Error: Memory re-allocation failed!\n");
        exit(1);
    }
    return new_ptr;
}

/* Custom free function */
void custom_free(void *ptr) {
    free(ptr);
}

int main() {
    /* Allocate memory for an integer array */
    int *arr = (int *)custom_malloc(10 * sizeof(int));

    /* Initialize the array elements */
    for (int i = 0; i < 10; i++) {
        arr[i] = i;
    }

    /* Print the array elements */
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    /* Re-allocate memory for the array to hold 20 elements */
    arr = (int *)custom_realloc(arr, 20 * sizeof(int));

    /* Initialize the new array elements */
    for (int i = 10; i < 20; i++) {
        arr[i] = i;
    }

    /* Print the new array elements */
    for (int i = 0; i < 20; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    /* Free the memory allocated for the array */
    custom_free(arr);

    return 0;
}