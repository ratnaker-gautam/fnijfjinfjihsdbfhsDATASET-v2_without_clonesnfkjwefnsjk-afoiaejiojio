//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

//Function to get maximum value from an array
int getMax(int arr[], int n)
{
    int max = arr[0];
    for(int i=1;i<n;i++)
    {
        if(arr[i]>max)
        {
            max = arr[i];
        }
    }
    return max;
}

//Function to perform bucket sort
void bucketSort(int arr[], int n)
{
    int max = getMax(arr,n);
    int bucketSize = max/n;
    int numberOfBuckets = max/bucketSize + 1;
    int *bucket[numberOfBuckets];
    for(int i=0;i<numberOfBuckets;i++)
    {
        bucket[i] = (int *)malloc(n*sizeof(int));
    }

    //Distribute elements into the buckets
    for(int i=0;i<n;i++)
    {
        int bucketIndex = arr[i]/bucketSize;
        int indexInBucket = 0;
        for(int j=0;j<bucketIndex;j++)
        {
            indexInBucket += bucketSize;
        }
        bucket[bucketIndex][indexInBucket] = arr[i];
    }

    //Sort the buckets
    for(int i=0;i<numberOfBuckets;i++)
    {
        int j=0;
        while(j<n)
        {
            int temp = bucket[i][j];
            int k = j;
            while(k<n && bucket[i][k]<temp)
            {
                k++;
            }
            if(k!=j)
            {
                int swap = bucket[i][j];
                bucket[i][j] = bucket[i][k];
                bucket[i][k] = swap;
            }
            j++;
        }
    }

    //Combine the sorted buckets
    int index = 0;
    for(int i=0;i<numberOfBuckets;i++)
    {
        for(int j=0;j<n;j++)
        {
            arr[index] = bucket[i][j];
            index++;
        }
    }
    for(int i=0;i<numberOfBuckets;i++)
    {
        free(bucket[i]);
    }
}

//Main function
int main()
{
    int arr[] = {10,7,8,9,1,5};
    int n = sizeof(arr)/sizeof(arr[0]);
    bucketSort(arr,n);
    printf("Sorted array: ");
    for(int i=0;i<n;i++)
    {
        printf("%d ",arr[i]);
    }
    printf("\n");
    return 0;
}