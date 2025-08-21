//Gemma-7B DATASET v1.0 Category: Table Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUMBER 10

int main()
{
    // Create an array of numbers
    int numbers[MAX_NUMBER] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Shuffle the array
    shuffle(numbers, MAX_NUMBER);

    // Print the shuffled array
    for (int i = 0; i < MAX_NUMBER; i++)
    {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    // Find the median of the shuffled array
    int median = findMedian(numbers, MAX_NUMBER);

    // Print the median
    printf("The median of the shuffled array is: %d", median);

    return 0;
}

void shuffle(int *arr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int r = rand() % n;
            int temp = arr[r];
            arr[r] = arr[i];
            arr[i] = temp;
        }
    }
}

int findMedian(int *arr, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }

    int median = sum / 2;

    return median;
}