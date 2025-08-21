//Gemma-7B DATASET v1.0 Category: Greedy Algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int n, i, j, k, greed_algorithm(int **arr, int n);

    printf("Welcome to the Greedy Algorithm Party!\n");
    printf("Please provide the number of items you want to sort:");
    scanf("%d", &n);

    int **arr = (int **)malloc(n * sizeof(int *));
    for (i = 0; i < n; i++)
    {
        arr[i] = (int *)malloc(2 * sizeof(int));
    }

    printf("Now, please provide the weights and values of each item:");
    for (i = 0; i < n; i++)
    {
        scanf("%d %d", &arr[i][0], &arr[i][1]);
    }

    k = greed_algorithm(arr, n);

    printf("The total weight of the items selected is: %d\n", k);
    printf("The total value of the items selected is: %d\n", arr[k - 1][1]);

    free(arr);

    return 0;
}

int greed_algorithm(int **arr, int n)
{
    int i, j, total_weight = 0, total_value = 0, current_item = 0, max_ratio = 0;

    for (i = 0; i < n; i++)
    {
        int ratio = arr[i][1] / arr[i][0];
        if (ratio > max_ratio)
        {
            max_ratio = ratio;
            current_item = i;
        }
    }

    total_weight += arr[current_item][0];
    total_value += arr[current_item][1];

    return total_weight;
}