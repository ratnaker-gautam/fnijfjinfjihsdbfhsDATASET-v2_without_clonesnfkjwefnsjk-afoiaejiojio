//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

int main()
{
    int n = MAX;
    int arr[n];
    int i, target;

    // Populate the array
    for (i = 0; i < n; i++)
    {
        arr[i] = rand() % 1000;
    }

    // Get the target
    printf("Enter the target: ");
    scanf("%d", &target);

    // Search for the target
    int result = search(arr, n, target);

    // Print the result
    if (result == -1)
    {
        printf("Target not found.\n");
    }
    else
    {
        printf("Target found at index %d.\n", result);
    }

    return 0;
}

int search(int *arr, int n, int target)
{
    int i = 0;
    while (i < n)
    {
        if (arr[i] == target)
        {
            return i;
        }
        else if (arr[i] < target)
        {
            i++;
        }
        else
        {
            return -1;
        }
    }

    return -1;
}