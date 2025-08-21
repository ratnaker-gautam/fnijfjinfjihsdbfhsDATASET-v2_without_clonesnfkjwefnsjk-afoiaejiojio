//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUCKET_SIZE 100

// Function to implement Bucket Sort algorithm
void BucketSort(int arr[], int size)
{
    int *buckets[10]; // Array of 10 buckets
    int *temp[10]; // Array of 10 temp arrays
    int i, j, k, n;

    // Initialize buckets with null pointers
    for (i = 0; i < 10; i++)
        buckets[i] = NULL;

    // Insert each element into its corresponding bucket
    for (i = 0; i < size; i++)
    {
        n = (int)log10(arr[i]);
        k = n - 1;

        while (k >= 0)
        {
            j = k + 1;

            while (j < 10)
            {
                if (buckets[j] == NULL)
                {
                    buckets[j] = (int *)malloc(BUCKET_SIZE * sizeof(int));
                    memset(buckets[j], 0, BUCKET_SIZE * sizeof(int));
                }

                if (buckets[j]!= NULL)
                {
                    if (arr[i] <= buckets[j][BUCKET_SIZE - 1])
                    {
                        buckets[j][BUCKET_SIZE - 1] = arr[i];
                        break;
                    }
                    else
                    {
                        for (; j < 10; j++)
                        {
                            if (buckets[j]!= NULL)
                                break;
                        }

                        buckets[j] = (int *)realloc(buckets[j], (j + 1) * BUCKET_SIZE * sizeof(int));
                        memmove(&buckets[j][BUCKET_SIZE], &buckets[j][0], (j - 1) * BUCKET_SIZE * sizeof(int));

                        buckets[j][0] = arr[i];
                        break;
                    }
                }

                j++;
            }

            k = j - 1;
        }
    }

    // Merge all buckets into a single sorted array
    for (i = 1; i < 10; i++)
    {
        if (buckets[i]!= NULL)
        {
            for (j = 0; j < BUCKET_SIZE; j++)
                arr[i * BUCKET_SIZE + j] = buckets[i][j];

            free(buckets[i]);
        }
    }
}

int main()
{
    int i, size, arr[100];
    srand(time(NULL)); // Seed random number generator

    // Generate random array
    for (i = 0; i < 100; i++)
        arr[i] = rand() % 100;

    printf("Unsorted array: ");
    for (i = 0; i < 100; i++)
        printf("%d ", arr[i]);
    printf("\n");

    // Sort the array using Bucket Sort algorithm
    BucketSort(arr, 100);

    printf("Sorted array: ");
    for (i = 0; i < 100; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}