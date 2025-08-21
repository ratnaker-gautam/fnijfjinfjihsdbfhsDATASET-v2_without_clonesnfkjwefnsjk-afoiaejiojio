//Falcon2-11B DATASET v1.0 Category: Searching algorithm ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

// function to perform binary search
int binarySearch(int array[], int start, int end, int key)
{
    if (start <= end)
    {
        int mid = start + (end - start) / 2;

        if (array[mid] == key)
            return mid;

        if (array[mid] > key)
            return binarySearch(array, start, mid - 1, key);

        return binarySearch(array, mid + 1, end, key);
    }

    return -1;
}

// function to perform linear search
int linearSearch(int array[], int size, int key)
{
    for (int i = 0; i < size; i++)
    {
        if (array[i] == key)
            return i;
    }

    return -1;
}

// function to perform search using both linear and binary search
void search(int array[], int size, int key)
{
    int linear_index = linearSearch(array, size, key);
    int binary_index = binarySearch(array, 0, size - 1, key);

    printf("Linear Search: %d\n", linear_index);
    printf("Binary Search: %d\n", binary_index);
}

int main()
{
    int array[] = {2, 5, 7, 9, 10, 11, 12, 15, 18, 20};
    int size = sizeof(array) / sizeof(array[0]);
    int key = 7;

    search(array, size, key);

    return 0;
}