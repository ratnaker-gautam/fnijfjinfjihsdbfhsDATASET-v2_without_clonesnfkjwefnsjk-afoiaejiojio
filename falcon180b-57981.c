//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000
#define MIN 0

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n)
{
    int i, j, k, index;
    int bucket[MAX];

    // Initialize all buckets as empty
    for (i = 0; i < MAX; i++)
        bucket[i] = -1;

    // Put each element in its corresponding bucket
    for (i = 0; i < n; i++)
    {
        index = arr[i] / 10;
        if (bucket[index] == -1)
            bucket[index] = i;
        else
        {
            j = bucket[index];
            while (bucket[index + 1]!= -1)
                index++;
            bucket[index] = i;
        }
    }

    // Concatenate all buckets
    i = 0;
    for (j = 0; j < MAX; j++)
    {
        if (bucket[j]!= -1)
        {
            arr[i++] = bucket[j];
            while (bucket[j]!= -1)
            {
                k = bucket[j];
                bucket[j] = -1;
                j = k;
            }
        }
    }
}

// Function to print an array
void printArray(int arr[], int size)
{
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Driver code
int main()
{
    int arr[] = { 23, 45, 67, 12, 34, 89, 56, 78 };
    int n = sizeof(arr) / sizeof(arr[0]);

    // Sort the array
    bucketSort(arr, n);

    // Print the sorted array
    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}