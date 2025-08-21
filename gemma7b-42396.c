//Gemma-7B DATASET v1.0 Category: Data mining ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

void main()
{
    int i, j, k, l, n, m, data[MAX], freq[MAX] = {0}, maxFreq = 0, freq_pos[MAX] = {0};

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements: ");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &data[i]);
    }

    for (i = 0; i < n; i++)
    {
        freq[data[i]]++;
    }

    for (i = 0; i < MAX; i++)
    {
        if (freq[i] > maxFreq)
        {
            maxFreq = freq[i];
            l = i;
        }
    }

    printf("The most frequent element is: %d with frequency %d\n", l, maxFreq);

    for (i = 0; i < n; i++)
    {
        if (data[i] == l)
        {
            freq_pos[i] = 1;
        }
    }

    printf("The positions of the most frequent element are: ");
    for (i = 0; i < n; i++)
    {
        if (freq_pos[i] == 1)
        {
            printf("%d ", i);
        }
    }

    printf("\n");

    return 0;
}