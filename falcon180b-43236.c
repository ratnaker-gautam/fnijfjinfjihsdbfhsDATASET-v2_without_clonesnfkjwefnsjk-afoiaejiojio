//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main()
{
    int arr[SIZE];
    int i, j, temp, count = 0;
    int num;

    //Seeding the random number generator
    srand(time(NULL));

    //Initializing the array
    for(i = 0; i < SIZE; i++)
    {
        arr[i] = rand() % 100;
    }

    //Bubble sort algorithm
    for(i = 0; i < SIZE - 1; i++)
    {
        for(j = 0; j < SIZE - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    //Printing the sorted array
    printf("Sorted array: ");
    for(i = 0; i < SIZE; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    //Reversing the array
    for(i = 0; i < SIZE / 2; i++)
    {
        temp = arr[i];
        arr[i] = arr[SIZE - i - 1];
        arr[SIZE - i - 1] = temp;
    }

    //Printing the reversed array
    printf("Reversed array: ");
    for(i = 0; i < SIZE; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    //Counting the number of even numbers in the array
    for(i = 0; i < SIZE; i++)
    {
        if(arr[i] % 2 == 0)
        {
            count++;
        }
    }

    //Printing the count of even numbers
    printf("Number of even numbers: %d\n", count);

    return 0;
}