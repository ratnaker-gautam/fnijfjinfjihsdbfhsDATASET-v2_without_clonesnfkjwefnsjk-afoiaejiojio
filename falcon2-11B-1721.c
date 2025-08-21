//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: portable
#include<stdio.h>
#include<stdlib.h>

void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

void sort(int *a, int n)
{
    int i, j, k, l;
    int buckets[100];
    int bucket_size;

    for(i = 0; i < n; i++)
    {
        buckets[i % 100]++;
    }

    for(k = 0; k < 100; k++)
    {
        bucket_size = buckets[k];

        for(l = 0; l < bucket_size; l++)
        {
            for(j = i+l; j < i+bucket_size; j++)
            {
                for(i = j-1; i >= 0; i--)
                {
                    if(a[i] > a[i+1])
                    {
                        swap(&a[i], &a[i+1]);
                    }
                }
            }
        }
    }
}

int main()
{
    int arr[] = {5, 2, 8, 1, 3, 9, 4, 7, 6};
    int n = sizeof(arr)/sizeof(arr[0]);

    printf("Original Array: ");
    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    sort(arr, n);

    printf("Sorted Array (in reverse order): ");
    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}