//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int arr[SIZE];

void init()
{
    int i;
    for(i=0; i<SIZE; i++)
    {
        arr[i] = rand() % 100;
    }
}

void bubblesort()
{
    int i, j, temp;
    for(i=0; i<SIZE-1; i++)
    {
        for(j=0; j<SIZE-i-1; j++)
        {
            if(arr[j] > arr[j+1])
            {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main()
{
    int i, start, end;
    double elapsed_time;

    srand(time(NULL));
    init();

    start = clock();
    bubblesort();
    end = clock();

    elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time taken for bubble sort: %lf seconds\n", elapsed_time);

    return 0;
}