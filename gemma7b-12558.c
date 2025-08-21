//Gemma-7B DATASET v1.0 Category: Memory management ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

void* my_malloc(int size);
void my_free(void* ptr);

int main()
{
    int i = 0;
    void* ptr = NULL;

    // Allocate memory for an array of 10 integers
    ptr = my_malloc(10 * sizeof(int));

    // Initialize the array
    for (i = 0; i < 10; i++)
    {
        ((int*)ptr)[i] = i + 1;
    }

    // Print the array
    for (i = 0; i < 10; i++)
    {
        printf("%d ", ((int*)ptr)[i]);
    }

    printf("\n");

    // Free the memory
    my_free(ptr);

    return 0;
}

void* my_malloc(int size)
{
    void* ptr = malloc(size);

    if (ptr == NULL)
    {
        printf("Error allocating memory.\n");
        exit(1);
    }

    return ptr;
}

void my_free(void* ptr)
{
    free(ptr);
}