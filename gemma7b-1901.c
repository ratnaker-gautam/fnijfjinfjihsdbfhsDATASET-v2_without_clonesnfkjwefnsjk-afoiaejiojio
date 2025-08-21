//Gemma-7B DATASET v1.0 Category: Sorting ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n = 5;
    int arr[] = {1, 3, 2, 4, 5};
    int i = 0;
    int j = 0;
    int k = 0;
    int paranoia = 0;

    while (i < n)
    {
        paranoia = 0;
        for (j = 0; j < n; j++)
        {
            for (k = 0; k < n; k++)
            {
                if (arr[j] < arr[k])
                {
                    paranoia = 1;
                }
            }
        }

        if (paranoia == 0)
        {
            printf("Array is sorted in ascending order.\n");
            break;
        }

        for (j = 0; j < n; j++)
        {
            for (k = 0; k < n; k++)
            {
                if (arr[j] > arr[k])
                {
                    int temp = arr[j];
                    arr[j] = arr[k];
                    arr[k] = temp;
                }
            }
        }

        i++;
    }

    return 0;
}