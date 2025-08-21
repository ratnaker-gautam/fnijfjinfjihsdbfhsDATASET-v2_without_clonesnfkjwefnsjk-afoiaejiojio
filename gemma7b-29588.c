//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Create a haystack (array) to store the love letters
    int haystack[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Define a comparison function to compare two love letters
    int compare_letters(int a, int b)
    {
        // Compare the emotional intensity of the letters
        return abs(haystack[a] - haystack[b]);
    }

    // Use the quicksort algorithm to sort the love letters in descending order
    quickSort(haystack, 0, 9, compare_letters);

    // Print the sorted love letters
    for (int i = 0; i < 10; i++)
    {
        printf("%d ", haystack[i]);
    }

    return 0;
}

// QuickSort Algorithm
void quickSort(int arr[], int low, int high, int (*compar)(int, int))
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high, compar);

        quickSort(arr, low, partitionIndex - 1, compar);
        quickSort(arr, partitionIndex + 1, high, compar);
    }
}

// Partition Function
int partition(int arr[], int low, int high, int (*compar)(int, int))
{
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j < high; j++)
    {
        if (compar(arr[j], pivot) < 0)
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