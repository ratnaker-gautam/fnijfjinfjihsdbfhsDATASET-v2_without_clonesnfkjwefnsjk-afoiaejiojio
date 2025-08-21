//Gemma-7B DATASET v1.0 Category: Data mining ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 100

void main()
{
    char **data = NULL;
    int **freq = NULL;
    int i, j, k, l, size, maxFreq = 0;

    // Allocate memory for data and freq
    data = (char **)malloc(MAX_SIZE * sizeof(char *));
    freq = (int **)malloc(MAX_SIZE * sizeof(int *));
    for (i = 0; i < MAX_SIZE; i++)
    {
        data[i] = (char *)malloc(MAX_SIZE * sizeof(char));
        freq[i] = (int *)malloc(MAX_SIZE * sizeof(int));
    }

    // Get the size of the data
    printf("Enter the number of documents: ");
    scanf("%d", &size);

    // Read the data
    printf("Enter the documents: ");
    for (i = 0; i < size; i++)
    {
        scanf("%s", data[i]);
    }

    // Calculate the frequency of each word
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            freq[i][j] = 0;
        }
        l = strlen(data[i]);
        for (k = 0; k < l; k++)
        {
            char word[MAX_SIZE] = "";
            word[0] = data[i][k];
            word[1] = '\0';
            freq[i][strcmp(word, "")]++;
        }
    }

    // Find the maximum frequency
    for (i = 0; i < size; i++)
    {
        for (j = 0; j < MAX_SIZE; j++)
        {
            if (freq[i][j] > maxFreq)
            {
                maxFreq = freq[i][j];
            }
        }
    }

    // Print the maximum frequency
    printf("The maximum frequency is: %d\n", maxFreq);

    // Free the memory
    for (i = 0; i < MAX_SIZE; i++)
    {
        free(data[i]);
        free(freq[i]);
    }
    free(data);
    free(freq);

    return 0;
}