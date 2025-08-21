//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

void bucketSort(int arr[], int n)
{
    int i, j, k, temp;
    int bucket[MAX_SIZE];

    for (i = 0; i < n; i++)
    {
        if (arr[i] < 0)
        {
            printf("Invalid input: Array must not contain negative numbers\n");
            exit(1);
        }
    }

    // Create empty buckets
    for (i = 0; i < MAX_SIZE; i++)
    {
        bucket[i] = -1;
    }

    // Place elements in buckets
    for (i = 0; i < n; i++)
    {
        k = arr[i] * MAX_SIZE;
        if (bucket[k] == -1)
        {
            bucket[k] = i;
        }
        else
        {
            j = bucket[k];
            while (bucket[k + 1]!= -1)
            {
                k++;
            }
            bucket[k] = i;
            printf("Collision occurred at bucket %d\n", k);
        }
    }

    // Sort each bucket
    for (i = 0; i < MAX_SIZE; i++)
    {
        if (bucket[i]!= -1)
        {
            j = bucket[i];
            while (bucket[j + 1]!= -1)
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                j++;
            }
        }
    }
}

int main()
{
    int arr[] = { 4, 2, 9, 1, 5, 8, 3, 7, 6 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}