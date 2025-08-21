//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Quick Sort algorithm
void quickSort(int *arr, int low, int high)
{
    if (low < high)
    {
        int partitionIndex = partition(arr, low, high);

        quickSort(arr, low, partitionIndex - 1);
        quickSort(arr, partitionIndex + 1, high);
    }
}

// Partitioning algorithm
int partition(int *arr, int low, int high)
{
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++)
    {
        if (arr[j] < pivot)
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

// Merge Sort algorithm
void mergeSort(int *arr, int low, int high)
{
    if (low < high)
    {
        int mid = (low + high) / 2;
        
        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}

// Merging algorithm
void merge(int *arr, int low, int mid, int high)
{
    int i = low;
    int j = mid + 1;
    int k = 0;
    int *temp = (int *)malloc((high - low + 1) * sizeof(int));
    
    while (i <= mid && j <= high)
    {
        if (arr[i] < arr[j])
        {
            temp[k] = arr[i];
            i++;
        }
        else
        {
            temp[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i <= mid)
    {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= high)
    {
        temp[k] = arr[j];
        j++;
        k++;
    }
    
    for (i = low; i <= high; i++)
    {
        arr[i] = temp[i - low];
    }

    free(temp);
}

// Heap Sort algorithm
void heapSort(int *arr, int n)
{
    // Build a max heap
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }
    
    // One by one extract an element from heap and place it at the end of sorted array
    for (int i = n - 1; i >= 0; i--)
    {
        int temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        
        heapify(arr, i, 0);
    }
}

// Heapify algorithm
void heapify(int *arr, int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < n && arr[left] > arr[largest])
    {
        largest = left;
    }

    if (right < n && arr[right] > arr[largest])
    {
        largest = right;
    }

    if (largest != i)
    {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;
        
        heapify(arr, n, largest);
    }
}

// Counting Sort algorithm
void countingSort(int *arr, int n, int k)
{
    int *output = (int *)malloc(n * sizeof(int));
    int *count = (int *)calloc(k + 1, sizeof(int));
    
    for (int i = 0; i < n; i++)
    {
        count[arr[i]]++;
    }

    for (int i = 1; i <= k; i++)
    {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--)
    {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    for (int i = 0; i < n; i++)
    {
        arr[i] = output[i];
    }

    free(output);
    free(count);
}

// Radix Sort algorithm
void radixSort(int *arr, int n)
{
    int max = arr[0];
    
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }

    for (int exp = 1; max / exp > 0; exp *= 10)
    {
        countingSort(arr, n, max / exp);
    }
}

// Bucket Sort algorithm
void bucketSort(int *arr, int n)
{
    int max = arr[0];
    int min = arr[0];
    
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
        
        if (arr[i] < min)
        {
            min = arr[i];
        }
    }

    int bucketSize = (max - min) / n;
    int *buckets[n];
    
    for (int i = 0; i < n; i++)
    {
        buckets[i] = (int *)malloc(bucketSize * sizeof(int));
    }

    for (int i = 0; i < n; i++)
    {
        int bucketIndex = (arr[i] - min) / bucketSize;
        buckets[bucketIndex][i] = arr[i];
    }

    for (int i = 0; i < n; i++)
    {
        int bucketIndex = (arr[i] - min) / bucketSize;
        insertionSort(buckets[bucketIndex], bucketSize);
    }

    int index = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < bucketSize; j++)
        {
            arr[index] = buckets[i][j];
            index++;
        }
    }
}

// Insertion Sort algorithm
void insertionSort(int *arr, int n)
{
    int key, j;
    
    for (int i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;
        
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

int main()
{
    int arr[] = { 10, 7, 8, 9, 1, 5, 3, 6, 4, 2 };
    int n = sizeof(arr) / sizeof(arr[0]);
    
    // Uncomment any of the following sorting algorithms to use it
    
    // quickSort(arr, 0, n - 1);
    // mergeSort(arr, 0, n - 1);
    // heapSort(arr, n);
    // countingSort(arr, n, 10);
    // radixSort(arr, n);
    // bucketSort(arr, n);
    insertionSort(arr, n);
    
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }

    printf("\n");

    return 0;
}