//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: multivariable
#include <stdio.h>

// Function to do quick sort
void quickSort(int arr[], int low, int high)
{
    int i, j, temp;
    int pivot = arr[high];

    // Partition
    i = (low - 1);
    for (j = low; j <= high-1; j++)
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

    // Swap arr[i+1] and arr[high]
    temp = arr[i+1];
    arr[i+1] = arr[high];
    arr[high] = temp;

    // Recursive call for two sub-arrays
    if (low < i+1)
        quickSort(arr, low, i+1);

    if (i+1 < high)
        quickSort(arr, i+1, high);
}

int main()
{
    int arr[] = { 7, 1, 5, 3, 9, 2 };
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Given array is \n");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);

    quickSort(arr, 0, n-1);

    printf("\nSorted array is \n");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);

    return 0;
}