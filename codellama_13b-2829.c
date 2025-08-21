//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: safe
void bucketSort(int arr[], int n)
{
    int i, j;
    int minValue = arr[0];
    int maxValue = arr[0];
    int bucketSize = 5;
    int bucketCount = (maxValue - minValue) / bucketSize + 1;
    int* buckets[bucketCount];

    for (i = 0; i < bucketCount; i++)
    {
        buckets[i] = (int*)malloc(sizeof(int) * bucketSize);
    }

    for (i = 0; i < n; i++)
    {
        int bucketIndex = (arr[i] - minValue) / bucketSize;
        buckets[bucketIndex][i % bucketSize] = arr[i];
    }

    i = 0;
    for (j = 0; j < bucketCount; j++)
    {
        insertionSort(buckets[j], bucketSize);
        for (int k = 0; k < bucketSize; k++)
        {
            if (buckets[j][k] != 0)
            {
                arr[i++] = buckets[j][k];
            }
        }
    }

    for (i = 0; i < bucketCount; i++)
    {
        free(buckets[i]);
    }
}

void insertionSort(int arr[], int n)
{
    int i, j, key;
    for (i = 1; i < n; i++)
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
    int arr[] = {2, 5, 1, 7, 3, 4, 6, 9, 8};
    int n = sizeof(arr) / sizeof(arr[0]);
    bucketSort(arr, n);
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    return 0;
}