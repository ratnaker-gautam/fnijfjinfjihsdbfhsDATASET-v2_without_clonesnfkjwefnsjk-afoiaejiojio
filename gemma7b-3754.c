//Gemma-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

void bucket_sort(int **arr, int n)
{
    int i, j, k, buckets[n], min, max, mid;
    for (i = 0; i < n; i++)
    {
        buckets[i] = 0;
    }
    for (i = 0; i < n; i++)
    {
        min = arr[i][0];
        max = arr[i][1];
        buckets[min]++;
        buckets[max]++;
    }
    for (i = 0; i < n; i++)
    {
        mid = (buckets[i] - 1) / 2;
        arr[i][0] = buckets[i] - 1 - mid;
        arr[i][1] = buckets[i] - 1 - mid + mid;
    }
}

int main()
{
    int n, i, j, **arr;
    scanf("Enter the number of test cases: ", &n);
    for (i = 0; i < n; i++)
    {
        scanf("Enter the number of elements: ", &j);
        arr = (int **)malloc(j * sizeof(int *));
        for (j = 0; j < j; j++)
        {
            arr[j] = (int *)malloc(2 * sizeof(int));
        }
        for (j = 0; j < j; j++)
        {
            scanf("Enter the two integers: ", arr[j]);
        }
        bucket_sort(arr, j);
        for (j = 0; j < j; j++)
        {
            printf("The sorted integers are: %d %d\n", arr[j][0], arr[j][1]);
        }
        free(arr);
    }
    return 0;
}