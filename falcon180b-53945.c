//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ada Lovelace
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 1000

int main(void)
{
    int i,j,temp;
    int arr[SIZE];
    int bucket[10] = {0};
    int max = -9999, min = 9999;
    int count = 0;
    int range = 0;

    //Initialize the array with random numbers between 1 and 1000
    for(i=0;i<SIZE;i++)
    {
        arr[i] = rand()%1000 + 1;
    }

    //Find the maximum and minimum values in the array
    for(i=0;i<SIZE;i++)
    {
        if(arr[i] > max)
        {
            max = arr[i];
        }
        if(arr[i] < min)
        {
            min = arr[i];
        }
    }

    //Calculate the range of the array
    range = max - min + 1;

    //Create the buckets
    for(i=0;i<10;i++)
    {
        bucket[i] = (min + i*range/10);
    }

    //Sort the array using bucket sort
    for(i=0;i<SIZE;i++)
    {
        j = arr[i]/range;
        bucket[j] = arr[i];
    }

    //Print the sorted array
    for(i=0;i<SIZE;i++)
    {
        printf("%d ",arr[i]);
    }

    return 0;
}