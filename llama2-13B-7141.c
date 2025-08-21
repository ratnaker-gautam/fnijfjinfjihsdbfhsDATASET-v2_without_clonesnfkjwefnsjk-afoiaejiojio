//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100

// Definition of the compare function
int compare(const void *a, const void *b) {
    int num1 = *(int *)a;
    int num2 = *(int *)b;
    if (num1 > num2) {
        return 1;
    } else if (num1 < num2) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    int array[MAX_ARRAY_SIZE] = {42, 21, 13, 76, 5, 3, 2, 1};
    int i, j, temp;

    // Print the initial array
    printf("Initial array: ");
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using selection sort
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        // Find the smallest element
        int smallest = i;
        for (j = i + 1; j < MAX_ARRAY_SIZE; j++) {
            if (compare(array + i, array + j) < 0) {
                smallest = j;
            }
        }

        // Swap the smallest element with the current element
        temp = array[i];
        array[i] = array[smallest];
        array[smallest] = temp;

        // Print the updated array
        printf("Updated array: ");
        for (j = 0; j < MAX_ARRAY_SIZE; j++) {
            printf("%d ", array[j]);
        }
        printf("\n");
    }

    return 0;
}