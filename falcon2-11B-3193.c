//Falcon2-11B DATASET v1.0 Category: Memory management ; Style: immersive
#include <stdio.h>
#include <stdlib.h>

int main() {
    // Allocate memory for an array of integers
    int* arr = (int*)malloc(10 * sizeof(int));
    
    // Check if memory allocation was successful
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    // Initialize the array with some values
    for (int i = 0; i < 10; i++) {
        arr[i] = i;
    }
    
    // Print the array
    printf("Array:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    // Free the allocated memory
    free(arr);
    
    // Allocate memory for another array of integers
    int* arr2 = (int*)malloc(10 * sizeof(int));
    
    // Check if memory allocation was successful
    if (arr2 == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    // Initialize the array with some values
    for (int i = 0; i < 10; i++) {
        arr2[i] = i * 2;
    }
    
    // Print the array
    printf("Array 2:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");
    
    // Free the allocated memory
    free(arr2);
    
    return 0;
}