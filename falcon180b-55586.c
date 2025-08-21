//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 10
#define MAX_SIZE 100

int main()
{
    int nums[MAX_NUM];
    int sizes[MAX_NUM];
    int num_coins[MAX_NUM];
    int num_coins_used[MAX_NUM];
    int max_size = 0;
    int max_coins_used = 0;
    int i, j;
    int num_nums;
    int num_sizes;
    int total_coins_used = 0;

    srand(time(NULL));

    // Generate random numbers and sizes
    for (i = 0; i < MAX_NUM; i++)
    {
        nums[i] = rand() % MAX_SIZE + 1;
        sizes[i] = rand() % MAX_SIZE + 1;
    }

    // Initialize num_coins and num_coins_used arrays
    for (i = 0; i < MAX_NUM; i++)
    {
        num_coins[i] = 0;
        num_coins_used[i] = 0;
    }

    // Generate random number of numbers and sizes
    num_nums = rand() % MAX_NUM + 1;
    num_sizes = rand() % MAX_NUM + 1;

    // Generate random numbers and sizes
    for (i = 0; i < num_nums; i++)
    {
        nums[i] = rand() % MAX_SIZE + 1;
        sizes[i] = rand() % MAX_SIZE + 1;
    }

    // Sort the arrays in descending order
    for (i = 0; i < num_nums; i++)
    {
        for (j = i + 1; j < num_nums; j++)
        {
            if (sizes[i] < sizes[j])
            {
                int temp_size = sizes[i];
                sizes[i] = sizes[j];
                sizes[j] = temp_size;

                temp_size = nums[i];
                nums[i] = nums[j];
                nums[j] = temp_size;
            }
        }
    }

    // Initialize max_size and max_coins_used
    max_size = sizes[0];
    max_coins_used = 0;

    // Greedy algorithm to find minimum number of coins needed
    for (i = 0; i < num_nums; i++)
    {
        int num_coins_needed = nums[i] / sizes[i];
        num_coins_used[i] = num_coins_needed;
        total_coins_used += num_coins_needed;

        if (num_coins_needed > max_coins_used)
        {
            max_coins_used = num_coins_needed;
        }
    }

    printf("Minimum number of coins needed: %d\n", total_coins_used);
    printf("Maximum number of coins used: %d\n", max_coins_used);

    return 0;
}