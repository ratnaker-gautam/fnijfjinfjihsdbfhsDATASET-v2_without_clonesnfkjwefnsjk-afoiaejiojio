//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Function to sort an array of integers
    int sort(int arr[], int n)
    {
        int i, j, temp;
        for (i = 0; i < n-1; i++)
        {
            for (j = 0; j < n-i-1; j++)
            {
                if (arr[j] > arr[j+1])
                {
                    temp = arr[j];
                    arr[j] = arr[j+1];
                    arr[j+1] = temp;
                }
            }
        }
        return arr[n-1];
    }

    int median(int arr[], int n)
    {
        int i, j, mid;
        for (i = 0; i < n; i++)
            printf("%d ", arr[i]);
        printf("\n");

        if (n%2 == 0)
        {
            mid = n/2;
            return (sort(arr, mid) + sort(arr, n-mid))/2;
        }
        else
        {
            mid = (n+1)/2;
            return sort(arr, mid);
        }
    }

    int arr[100];
    int n;
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    printf("Median is %d\n", median(arr, n));

    return 0;
}