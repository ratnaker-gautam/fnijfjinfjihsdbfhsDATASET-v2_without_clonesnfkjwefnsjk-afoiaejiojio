//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the array
#define ARRAY_SIZE 10

// Define the range of values for the array
#define MIN_VALUE 0
#define MAX_VALUE 100

// Prototypes for the sorting functions
void bubbleSort(int *array, int size);
void selectionSort(int *array, int size);
void insertionSort(int *array, int size);
void mergeSort(int *array, int size);
void quickSort(int *array, int size);

// Main function
int main()
{
    srand(time(NULL));  // Seed the random number generator

    // Create an array of random numbers
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        array[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
    }

    // Print the unsorted array
    printf("Unsorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using the bubble sort algorithm
    bubbleSort(array, ARRAY_SIZE);

    // Print the sorted array
    printf("Bubble sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using the selection sort algorithm
    selectionSort(array, ARRAY_SIZE);

    // Print the sorted array
    printf("Selection sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using the insertion sort algorithm
    insertionSort(array, ARRAY_SIZE);

    // Print the sorted array
    printf("Insertion sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using the merge sort algorithm
    mergeSort(array, ARRAY_SIZE);

    // Print the sorted array
    printf("Merge sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Sort the array using the quick sort algorithm
    quickSort(array, ARRAY_SIZE);

    // Print the sorted array
    printf("Quick sorted array: ");
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}

// Bubble sort function
void bubbleSort(int *array, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (array[j] > array[j + 1])
            {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Selection sort function
void selectionSort(int *array, int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        int minIndex = i;
        for (int j = i + 1; j < size; j++)
        {
            if (array[j] < array[minIndex])
            {
                minIndex = j;
            }
        }
        int temp = array[i];
        array[i] = array[minIndex];
        array[minIndex] = temp;
    }
}

// Insertion sort function
void insertionSort(int *array, int size)
{
    for (int i = 1; i < size; i++)
    {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key)
        {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

// Merge sort function
void mergeSort(int *array, int size)
{
    if (size <= 1)
        return;

    int mid = size / 2;
    int left[mid];
    int right[size - mid];

    for (int i = 0; i < mid; i++)
        left[i] = array[i];

    for (int i = mid; i < size; i++)
        right[i - mid] = array[i];

    mergeSort(left, mid);
    mergeSort(right, size - mid);

    int i = 0, j = 0, k = 0;
    while (i < mid && j < size - mid)
    {
        if (left[i] <= right[j])
        {
            array[k] = left[i];
            i++;
        }
        else
        {
            array[k] = right[j];
            j++;
        }
        k++;
    }

    while (i < mid)
    {
        array[k] = left[i];
        i++;
        k++;
    }

    while (j < size - mid)
    {
        array[k] = right[j];
        j++;
        k++;
    }
}

// Quick sort function
void quickSort(int *array, int size)
{
    if (size <= 1)
        return;

    int pivot = array[size / 2];
    int left[size], right[size];
    int leftCount = 0, rightCount = 0;

    for (int i = 0; i < size; i++)
    {
        if (array[i] < pivot)
        {
            left[leftCount] = array[i];
            leftCount++;
        }
        else if (array[i] > pivot)
        {
            right[rightCount] = array[i];
            rightCount++;
        }
    }

    quickSort(left, leftCount);
    quickSort(right, rightCount);

    int i = 0, j = 0, k = 0;
    while (i < leftCount)
    {
        array[k] = left[i];
        i++;
        k++;
    }

    array[k] = pivot;
    k++;

    while (j < rightCount)
    {
        array[k] = right[j];
        j++;
        k++;
    }
}