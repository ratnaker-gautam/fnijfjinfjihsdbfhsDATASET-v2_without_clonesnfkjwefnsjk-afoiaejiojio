//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: recursive
#include <stdlib.h>
#include <stdio.h>

// Recursive function to allocate memory for a 2D array
int **allocate_2d_array(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        return NULL;
    }

    // Allocate memory for the array of rows
    int **array = (int **)malloc(sizeof(int *) * rows);
    if (array == NULL) {
        return NULL;
    }

    // Allocate memory for each row
    for (int i = 0; i < rows; i++) {
        array[i] = (int *)malloc(sizeof(int) * cols);
        if (array[i] == NULL) {
            // If any row allocation fails, free the previously allocated memory and return NULL
            for (int j = 0; j < i; j++) {
                free(array[j]);
            }
            free(array);
            return NULL;
        }
    }

    return array;
}

// Recursive function to free a 2D array
void free_2d_array(int **array, int rows) {
    if (rows <= 0 || array == NULL) {
        return;
    }

    // Free each row
    for (int i = 0; i < rows; i++) {
        free(array[i]);
    }

    // Free the array of rows
    free(array);
}

int main() {
    // Allocate a 2D array using the recursive function
    int **array = allocate_2d_array(3, 4);
    if (array == NULL) {
        printf("Error allocating memory for the array!\n");
        return EXIT_FAILURE;
    }

    // Initialize the array with some values
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            array[i][j] = i * j;
        }
    }

    // Print the array
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }

    // Free the array using the recursive function
    free_2d_array(array, 3);
    printf("Memory freed!\n");

    return EXIT_SUCCESS;
}