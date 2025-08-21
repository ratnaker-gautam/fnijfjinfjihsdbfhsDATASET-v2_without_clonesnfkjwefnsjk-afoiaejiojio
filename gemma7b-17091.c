//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int n, i, j, k, **arr, **heap;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    arr = (int *)malloc(n * sizeof(int));
    heap = (int *)malloc((n + 1) * sizeof(int));

    printf("Enter the elements: ");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    for (i = 0; i < n; i++)
    {
        heap[i] = arr[i];
    }

    heapify(heap, n);

    printf("The sorted array is: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", heap[i]);
    }

    free(arr);
    free(heap);

    return 0;
}

void heapify(int *heap, int n)
{
    int i, j, max_heap_size = n;

    for (i = n / 2 - 1; i >= 0; i--)
    {
        for (j = 2 * i + 1; j <= max_heap_size && heap[j] > heap[i]; j += 2)
        {
            int temp = heap[j];
            heap[j] = heap[i];
            heap[i] = temp;
        }
    }
}