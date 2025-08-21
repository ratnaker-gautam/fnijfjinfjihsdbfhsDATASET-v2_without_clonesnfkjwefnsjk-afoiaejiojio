//Falcon-180B DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Function to swap two elements
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to generate random numbers
void generateRandom(int arr[], int size)
{
    srand(time(NULL));

    for (int i = 0; i < size; i++)
    {
        arr[i] = rand() % 100;
    }
}

// Function to print the array
void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to perform bubble sort
void bubbleSort(int arr[], int size)
{
    int i, j;
    for (i = 0; i < size - 1; i++)
    {
        for (j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main()
{
    int arr[SIZE];

    // Generate random numbers
    generateRandom(arr, SIZE);

    // Print the unsorted array
    printf("Unsorted array:\n");
    printArray(arr, SIZE);

    // Perform bubble sort
    bubbleSort(arr, SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    printArray(arr, SIZE);

    return 0;
}