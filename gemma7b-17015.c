//Gemma-7B DATASET v1.0 Category: Data mining ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void main()
{
    char **data = NULL;
    int **freq = NULL;
    int i, j, k, n, m;

    // Allocate memory
    data = (char **)malloc(MAX * sizeof(char *));
    freq = (int **)malloc(MAX * sizeof(int *));
    for(i = 0; i < MAX; i++)
    {
        data[i] = (char *)malloc(MAX * sizeof(char));
        freq[i] = (int *)malloc(MAX * sizeof(int));
    }

    // Read data
    printf("Enter the number of documents: ");
    scanf("%d", &n);
    for(i = 0; i < n; i++)
    {
        printf("Enter the document %d: ", i + 1);
        scanf("%s", data[i]);
    }

    // Calculate frequency of words
    for(i = 0; i < n; i++)
    {
        char *word = data[i];
        int len = strlen(word);
        for(j = 0; j < len; j++)
        {
            char letter = word[j];
            if(letter >= 'a' && letter <= 'z')
            {
                int word_freq = freq[i][letter - 'a']++;
            }
        }
    }

    // Print frequency of words
    printf("The frequency of words is:\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < 26; j++)
        {
            printf("Word: %c, Frequency: %d\n", j + 'a', freq[i][j]);
        }
    }

    // Free memory
    for(i = 0; i < MAX; i++)
    {
        free(data[i]);
        free(freq[i]);
    }
    free(data);
    free(freq);

    return 0;
}