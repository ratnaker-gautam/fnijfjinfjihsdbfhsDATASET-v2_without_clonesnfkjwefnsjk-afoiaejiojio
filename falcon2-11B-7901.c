//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

// Function to print the contents of the dynamically allocated array
void printArray(int *arr, int size)
{
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to create a dynamically allocated array
int* createArray(int size)
{
    int *arr = NULL;

    if (size > 0) {
        arr = malloc(size * sizeof(int));
        if (arr == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }
        printf("Array created with size %d\n", size);
    }
    return arr;
}

// Function to free the dynamically allocated array
void freeArray(int *arr, int size)
{
    if (arr!= NULL) {
        free(arr);
        printf("Array freed successfully!\n");
    }
}

int main()
{
    int size = 5;
    int *arr = createArray(size);

    if (arr!= NULL) {
        for (int i = 0; i < size; i++) {
            arr[i] = i + 1;
        }

        printArray(arr, size);

        freeArray(arr, size);
    }

    return 0;
}