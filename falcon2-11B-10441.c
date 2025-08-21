//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>

void bucketSort(int arr[], int size)
{
    int bucket_size, i;
    int *bucket[1000];
    int *temp_arr;

    for(bucket_size = 0; bucket_size < 1000; bucket_size++)
    {
        bucket[bucket_size] = (int *)malloc(sizeof(int)*size);
    }

    for(i = 0; i < size; i++)
    {
        int index = (int)arr[i] % bucket_size;
        bucket[index][i] = arr[i];
    }

    for(i = 0; i < size; i++)
    {
        int index = (int)arr[i] % bucket_size;
        temp_arr = bucket[index];
        arr[i] = temp_arr[i];
    }

    free(bucket);
}

int main()
{
    int arr[] = {12, 4, 9, 5, 2, 10, 8, 6, 1, 7};
    int n = sizeof(arr)/sizeof(arr[0]);
    int i;

    for(i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    bucketSort(arr, n);

    for(i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}