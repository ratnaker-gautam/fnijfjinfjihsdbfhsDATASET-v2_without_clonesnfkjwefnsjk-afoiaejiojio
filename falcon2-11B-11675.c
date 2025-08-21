//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: protected
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

// Function to sort an array using bucket sort
void bucketSort(int arr[], int n)
{
    int i, j, k, min_ele, num_ele;
    int bucket[26];

    // Calculate the minimum element
    min_ele = arr[0];
    for (i = 1; i < n; i++)
        if (arr[i] < min_ele)
            min_ele = arr[i];

    // Initialize the array
    for (i = 0; i < 26; i++)
        bucket[i] = 0;

    // Assign elements to buckets
    for (i = 0; i < n; i++)
    {
        j = arr[i] - 'a';
        bucket[j]++;
    }

    // Calculate the number of elements in each bucket
    num_ele = 0;
    for (i = 0; i < 26; i++)
        num_ele += bucket[i];

    // Initialize the array for storing sorted elements
    int *new_arr = (int *)malloc(sizeof(int) * num_ele);

    // Copy the elements to new array
    for (i = 0; i < 26; i++)
    {
        for (j = 0; j < bucket[i]; j++)
        {
            new_arr[j] = arr[i * n + j];
        }
    }

    // Copy the elements from new array to original array
    for (i = 0; i < num_ele; i++)
        arr[i] = new_arr[i];
}

// Function to print the elements of an array
void printArray(int arr[], int size)
{
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main()
{
    int arr[] = {64, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array: ");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted Array: ");
    printArray(arr, n);

    return 0;
}