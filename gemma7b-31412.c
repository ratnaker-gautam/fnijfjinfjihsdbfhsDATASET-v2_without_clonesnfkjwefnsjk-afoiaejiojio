//Gemma-7B DATASET v1.0 Category: Table Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Create an array of numbers
    int numbers[MAX_NUM];

    // Populate the array with random numbers
    for (int i = 0; i < MAX_NUM; i++)
    {
        numbers[i] = rand() % MAX_NUM + 1;
    }

    // Sort the array in descending order
    quickSort(numbers, MAX_NUM);

    // Print the sorted array
    for (int i = 0; i < MAX_NUM; i++)
    {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    return 0;
}

void quickSort(int *arr, int n)
{
    quickSortHelper(arr, 0, n - 1);
}

void quickSortHelper(int *arr, int low, int high)
{
    int partitionIndex = partition(arr, low, high);

    if (low < partitionIndex - 1)
    {
        quickSortHelper(arr, low, partitionIndex - 2);
    }

    if (high > partitionIndex)
    {
        quickSortHelper(arr, partitionIndex + 1, high);
    }
}

int partition(int *arr, int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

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

    return i + 1;
}