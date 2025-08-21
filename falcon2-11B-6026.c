//Falcon2-11B DATASET v1.0 Category: Educational ; Style: all-encompassing
#include <stdio.h>

// Function to print a 2D array
void printArray(int array[][5], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}

// Function to add two 2D arrays
int addArray(int array1[][5], int array2[][5], int n)
{
    int sum[n][5];
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            sum[i][j] = array1[i][j] + array2[i][j];
        }
    }
    return sum[0][0];
}

int main()
{
    int array1[5][5] = { {1, 2, 3, 4, 5},
                      {6, 7, 8, 9, 10},
                      {11, 12, 13, 14, 15},
                      {16, 17, 18, 19, 20},
                      {21, 22, 23, 24, 25} };
    int array2[5][5] = { {26, 27, 28, 29, 30},
                      {31, 32, 33, 34, 35},
                      {36, 37, 38, 39, 40},
                      {41, 42, 43, 44, 45},
                      {46, 47, 48, 49, 50} };
    int n = 5;

    printf("Array 1: \n");
    printArray(array1, n);
    printf("Array 2: \n");
    printArray(array2, n);

    printf("Sum of arrays 1 and 2: %d\n", addArray(array1, array2, n));

    return 0;
}