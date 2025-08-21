//Gemma-7B DATASET v1.0 Category: Geometric algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAX 1000

void find_median(int arr[], int n);
void find_mode(int arr[], int n);
void find_centroid(int arr[], int n);

int main()
{
    int arr[MAX] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30};
    int n = sizeof(arr) / sizeof(int);

    find_median(arr, n);
    find_mode(arr, n);
    find_centroid(arr, n);

    return 0;
}

void find_median(int arr[], int n)
{
    int i, sum = 0, median;

    for (i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    median = sum / n;

    printf("The median of the array is: %d\n", median);
}

void find_mode(int arr[], int n)
{
    int i, count = 0, mode = 0;

    for (i = 0; i < n; i++)
    {
        int current_count = 0;

        for (int j = 0; j < n; j++)
        {
            if (arr[j] == arr[i])
            {
                current_count++;
            }
        }

        if (current_count > count)
        {
            count = current_count;
            mode = arr[i];
        }
    }

    printf("The mode of the array is: %d\n", mode);
}

void find_centroid(int arr[], int n)
{
    int i, sum = 0, centroid;

    for (i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    centroid = sum / n;

    printf("The centroid of the array is: %d\n", centroid);
}