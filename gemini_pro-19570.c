//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

// Linus Torvalds style sorting function
void torvalds_sort(int *array, int size)
{
    int i, j, temp;

    // Iterate over the array
    for (i = 0; i < size; i++)
    {
        // Find the smallest element in the unsorted portion of the array
        for (j = i + 1; j < size; j++)
        {
            if (array[j] < array[i])
            {
                // Swap the smallest element with the current element
                temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
}

// Print the array
void print_array(int *array, int size)
{
    int i;

    for (i = 0; i < size; i++)
    {
        printf("%d ", array[i]);
    }

    printf("\n");
}

int main(void)
{
    int array[] = {5, 3, 1, 2, 4};
    int size = sizeof(array) / sizeof(array[0]);

    // Sort the array
    torvalds_sort(array, size);

    // Print the sorted array
    print_array(array, size);

    return 0;
}