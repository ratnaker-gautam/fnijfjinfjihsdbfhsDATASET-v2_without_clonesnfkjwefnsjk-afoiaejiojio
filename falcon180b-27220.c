//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define ARRAY_SIZE 1000000

void generate_array(int arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = rand() % 100;
    }
}

void bubble_sort(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main()
{
    int arr[ARRAY_SIZE];
    int i;

    srand(time(0));

    printf("Generating array...\n");
    generate_array(arr, ARRAY_SIZE);

    printf("Array generated!\n");
    printf("Sorting array...\n");

    for (i = 0; i < 5; i++)
    {
        bubble_sort(arr, ARRAY_SIZE);
    }

    printf("Array sorted!\n");

    return 0;
}