//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void shuffle(int arr[], int n)
{
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void display(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void match(int arr[], int n, int index)
{
    int i, j;
    for (i = 0; i < n - 1; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (arr[i] == arr[j])
            {
                if (index!= i && index!= j)
                {
                    index = j;
                }
            }
        }
    }
}

int main()
{
    int n, i, j, index;
    srand(time(NULL));
    n = 10;
    int arr[n];

    for (i = 0; i < n; i++)
    {
        arr[i] = i + 1;
    }

    shuffle(arr, n);
    display(arr, n);

    index = -1;
    for (i = 0; i < n; i++)
    {
        match(arr, n, index);
        index = -1;
    }

    printf("Game over!\n");
    printf("The winner is player %d\n", index);

    return 0;
}