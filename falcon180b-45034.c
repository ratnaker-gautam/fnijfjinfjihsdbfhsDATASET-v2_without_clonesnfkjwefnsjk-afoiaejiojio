//Falcon-180B DATASET v1.0 Category: Data mining ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define MAX_VALUE 100

void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}

void bubbleSort(int arr[], int n)
{
    int i, j;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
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
    int i, j, k;
    int arr[N];

    srand(time(NULL));

    for (i = 0; i < N; i++)
    {
        arr[i] = rand() % MAX_VALUE;
    }

    bubbleSort(arr, N);

    printf("Sorted array: \n");
    for (i = 0; i < N; i++)
    {
        printf("%d ", arr[i]);
    }

    return 0;
}