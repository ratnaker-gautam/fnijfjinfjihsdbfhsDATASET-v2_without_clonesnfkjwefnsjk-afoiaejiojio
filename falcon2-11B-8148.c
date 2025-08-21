//Falcon2-11B DATASET v1.0 Category: Sorting ; Style: complete
#include<stdio.h>
#include<stdlib.h>

//This function is used to swap the values of two variables
void swap(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

//This function is used to sort an array
void sort(int *array, int n)
{
    int i, j, temp;
    
    //Run until the last element of the array
    for (i = 0; i < n-1; i++)
    {
        //Run until the second last element of the array
        for (j = 0; j < n-i-1; j++)
        {
            //If the current element is greater than the next element
            if (array[j] > array[j+1])
            {
                //Swap the two elements
                swap(&array[j], &array[j+1]);
            }
        }
    }
}

//This function is used to print an array
void printArray(int *array, int n)
{
    int i;
    
    printf("Sorted Array: \n");
    
    //Run until the last element of the array
    for (i = 0; i < n; i++)
    {
        printf("%d ", array[i]);
    }
}

int main()
{
    int array[] = {64, 25, 12, 22, 11};
    int n = sizeof(array)/sizeof(array[0]);
    
    printf("Unsorted Array: \n");
    
    //Run until the last element of the array
    for (int i = 0; i < n; i++)
    {
        printf("%d ", array[i]);
    }
    
    printf("\n");
    
    //Call the sorting function
    sort(array, n);
    
    //Call the print function
    printArray(array, n);
    
    return 0;
}