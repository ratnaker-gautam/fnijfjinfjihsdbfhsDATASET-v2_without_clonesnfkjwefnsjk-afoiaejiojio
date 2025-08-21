//Falcon2-11B DATASET v1.0 Category: Performance-Critical Component ; Style: realistic
#include <stdio.h>
#include <time.h>

// Function to partition the array around a pivot element
int partition(int arr[], int low, int high)
{
    // Select the last element as pivot
    int pivot = arr[high];
    int i = (low - 1);

    // Iterate through the array
    for (int j = low; j <= high - 1; j++)
    {
        // If current element is smaller than or equal to pivot
        if (arr[j] <= pivot)
        {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    // Swap the pivot element with the element at the i position
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return (i + 1);
}

// Function to sort the array using QuickSort algorithm
void quicksort(int arr[], int low, int high)
{
    if (low < high)
    {
        // Find pivot element
        int pi = partition(arr, low, high);

        // Recursively sort the smaller and larger partitions
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

// Function to generate random integers within a specified range
void generateRandomArray(int arr[], int size, int min, int max)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = min + rand() % (max - min + 1);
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

int main()
{
    // Generate a random array of size 10
    int arr[10];
    generateRandomArray(arr, 10, 0, 100);

    // Sort the array using QuickSort algorithm
    clock_t start, end;
    start = clock();
    quicksort(arr, 0, 9);
    end = clock();

    // Print the sorted array
    printf("Sorted Array: \n");
    printArray(arr, 10);

    // Print the time taken to sort the array
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);

    return 0;
}