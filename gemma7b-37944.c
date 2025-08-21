//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int arr[MAX] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int target = 5;
    int i, search(int *, int, int);

    for (i = 0; i < MAX; i++)
    {
        if (arr[i] == target)
        {
            printf("Target found at index %d", i);
            break;
        }
    }

    if (search(arr, target, MAX) == -1)
    {
        printf("Target not found");
    }

    return 0;
}

int search(int *arr, int target, int n)
{
    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = (low + high) / 2;

        if (arr[mid] == target)
        {
            return mid;
        }
        else if (arr[mid] < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}