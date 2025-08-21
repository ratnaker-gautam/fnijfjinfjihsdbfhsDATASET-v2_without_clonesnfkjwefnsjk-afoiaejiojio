//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

// I'm Linus Torvalds, and I'm here to bucket sort your array.

int main(int argc, char *argv[])
{
    // First, we need an array to sort.
    int arr[] = { 5, 3, 1, 7, 4, 1, 2, 8, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Now, we need to find the maximum value in the array.
    int max = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    // Next, we need to create an array of buckets.
    int buckets[max + 1];
    for (int i = 0; i < max + 1; i++)
    {
        buckets[i] = 0;
    }

    // Now, we can distribute the elements of the input array into the buckets.
    for (int i = 0; i < n; i++)
    {
        buckets[arr[i]]++;
    }

    // Finally, we can concatenate the elements of the buckets into a sorted array.
    int sorted[n];
    int index = 0;
    for (int i = 0; i < max + 1; i++)
    {
        for (int j = 0; j < buckets[i]; j++)
        {
            sorted[index++] = i;
        }
    }

    // And we're done!
    for (int i = 0; i < n; i++)
    {
        printf("%d ", sorted[i]);
    }
    printf("\n");

    return 0;
}