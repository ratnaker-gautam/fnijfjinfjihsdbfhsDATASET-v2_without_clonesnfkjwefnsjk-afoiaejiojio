//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void main()
{
    int n, i, j, k, arr[MAX], heap[MAX], hsize = 0;

    printf("Enter the number of items: ");
    scanf("%d", &n);

    printf("Enter the items: ");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    for (i = 0; i < n; i++)
    {
        insert(arr[i], heap, &hsize);
    }

    printf("The heap is:");
    for (i = 0; i < hsize; i++)
    {
        printf(" %d ", heap[i]);
    }

    printf("\nThe sorted items are:");
    for (i = 0; i < n; i++)
    {
        printf(" %d ", extract(heap, &hsize));
    }

    return 0;
}

void insert(int item, int **heap, int *hsize)
{
    heap[*hsize] = item;
    (*hsize)++;
    swimUp(heap, *hsize);
}

void extract(int **heap, int *hsize)
{
    int item = heap[0];
    heap[0] = heap[*hsize - 1];
    (*hsize)--;
    swimDown(heap, 0, *hsize - 1);
    return item;
}

void swimUp(int **heap, int hsize)
{
    int i = hsize - 1;

    while (i > 0 && heap[i] < heap[i/2])
    {
        int temp = heap[i];
        heap[i] = heap[i/2];
        heap[i/2] = temp;
        i /= 2;
    }
}

void swimDown(int **heap, int i, int hsize)
{
    int left = 2 * i + 1;
    int right = 2 * i;

    if (left <= hsize - 1 && heap[left] > heap[i])
    {
        int temp = heap[i];
        heap[i] = heap[left];
        heap[left] = temp;
        i = left;
    }

    if (right <= hsize - 1 && heap[right] > heap[i])
    {
        int temp = heap[i];
        heap[i] = heap[right];
        heap[right] = temp;
        i = right;
    }

    if (i != hsize - 1)
    {
        swimDown(heap, i, hsize);
    }
}