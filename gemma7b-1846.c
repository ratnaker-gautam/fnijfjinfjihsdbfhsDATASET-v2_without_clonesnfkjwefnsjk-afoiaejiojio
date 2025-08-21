//Gemma-7B DATASET v1.0 Category: Data mining ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{

    // Define an array of integers
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    // Calculate the mean of the array
    int mean = calculateMean(arr, 10);

    // Print the mean
    printf("The mean of the array is: %d", mean);

    // Find the outlier in the array
    int outlier = findOutlier(arr, 10);

    // Print the outlier
    printf("The outlier in the array is: %d", outlier);

    // Calculate the standard deviation of the array
    int stdDev = calculateStdDev(arr, 10);

    // Print the standard deviation
    printf("The standard deviation of the array is: %d", stdDev);

    return 0;
}

int calculateMean(int *arr, int n)
{
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }
    return sum / n;
}

int findOutlier(int *arr, int n)
{
    int range = calculateRange(arr, n);
    for (int i = 0; i < n; i++)
    {
        if (abs(arr[i] - calculateMean(arr, n)) > range)
        {
            return arr[i];
        }
    }
    return -1;
}

int calculateRange(int *arr, int n)
{
    int max = arr[0];
    int min = arr[0];
    for (int i = 0; i < n; i++)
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
    return max - min;
}

int calculateStdDev(int *arr, int n)
{
    int mean = calculateMean(arr, n);
    int sumSq = 0;
    for (int i = 0; i < n; i++)
    {
        sumSq += (arr[i] - mean) * (arr[i] - mean);
    }
    return sqrt(sumSq / (n - 1));
}