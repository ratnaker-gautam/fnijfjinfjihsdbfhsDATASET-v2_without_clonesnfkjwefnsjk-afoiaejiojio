//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main()
{
    int n, i, j, max_sum = 0, curr_sum = 0;
    int arr[MAX];
    srand(time(NULL));

    //Generate random array
    for (i = 0; i < MAX; i++)
    {
        arr[i] = rand() % 100;
        printf("%d ", arr[i]);
    }
    printf("\n");

    //Calculate maximum sum
    for (i = 0; i < MAX; i++)
    {
        curr_sum += arr[i];
        if (curr_sum > max_sum)
        {
            max_sum = curr_sum;
        }
        if (curr_sum < 0)
        {
            curr_sum = 0;
        }
    }

    //Find the maximum sum of a subarray ending at each index
    for (i = MAX - 1; i >= 0; i--)
    {
        curr_sum = 0;
        for (j = i; j < MAX; j++)
        {
            curr_sum += arr[j];
            if (curr_sum > max_sum)
            {
                max_sum = curr_sum;
            }
            if (curr_sum < 0)
            {
                curr_sum = 0;
            }
        }
    }

    printf("Maximum sum: %d\n", max_sum);

    return 0;
}