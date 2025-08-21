//Gemma-7B DATASET v1.0 Category: Data mining ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void main()
{
    char **data = NULL;
    int **freq = NULL;
    int i, j, k, l, n, m, maxFreq = 0, itemset_size = 0;
    char itemset[MAX];

    // Allocate memory
    data = (char **)malloc(MAX * sizeof(char *));
    freq = (int **)malloc(MAX * sizeof(int *));
    for (i = 0; i < MAX; i++)
    {
        data[i] = (char *)malloc(MAX * sizeof(char));
        freq[i] = (int *)malloc(MAX * sizeof(int));
    }

    // Read data
    printf("Enter the number of items: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter item %d: ", i + 1);
        scanf("%s", data[i]);
    }

    // Calculate frequency
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (i == j)
            {
                freq[i][j] = 1;
            }
            else
            {
                freq[i][j] = 0;
            }
        }
    }

    // Find maximum frequency
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (freq[i][j] > maxFreq)
            {
                maxFreq = freq[i][j];
            }
        }
    }

    // Print itemset
    printf("The itemset of maximum frequency is: ");
    itemset_size = 0;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (freq[i][j] == maxFreq)
            {
                itemset[itemset_size++] = data[i][0];
            }
        }
    }

    for (i = 0; i < itemset_size; i++)
    {
        printf("%c ", itemset[i]);
    }

    printf("\n");

    // Free memory
    for (i = 0; i < MAX; i++)
    {
        free(data[i]);
        free(freq[i]);
    }
    free(data);
    free(freq);

    return 0;
}