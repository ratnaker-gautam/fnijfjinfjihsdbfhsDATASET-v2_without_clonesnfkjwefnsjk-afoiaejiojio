//Falcon2-11B DATASET v1.0 Category: Sorting ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Function to sort an array
void sortArray(int arr[], int n)
{
    int i, j, temp;

    //One by one move boundary of unsorted subarray
    for (i = 0; i < n-1; i++)
    {
        //Find the minimum element in unsorted array
        for (j = i+1; j < n; j++)
        {
            if (arr[i] > arr[j])
            {
                //swap the found minimum element with the first element
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

//Function to print an array
void printArray(int arr[], int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

//Driver program
int main()
{
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr)/sizeof(arr[0]);

    //Print the initial array
    printf("Initial array: \n");
    printArray(arr, n);

    //Sort the array
    sortArray(arr, n);

    //Print the sorted array
    printf("Sorted array: \n");
    printArray(arr, n);

    return 0;
}