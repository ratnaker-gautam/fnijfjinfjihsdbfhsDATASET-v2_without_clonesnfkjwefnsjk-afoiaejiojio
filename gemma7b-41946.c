//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Function to compare two integers
int compare(int a, int b)
{
    return a - b;
}

int main()
{

    // Create an array of integers
    int arr[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

    // Sort the array in descending order using quicksort algorithm
    quickSort(arr, 0, 9);

    // Print the sorted array
    for (int i = 0; i < 10; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    // Find the median of the sorted array
    int median = arr[5];

    // Print the median
    printf("The median of the sorted array is: %d", median);

    return 0;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high);

        quickSort(arr, low, partitionIndex - 1);
        quickSort(arr, partitionIndex + 1, high);
    }
}

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;

            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return (i + 1);
}