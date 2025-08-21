//Gemma-7B DATASET v1.0 Category: Data mining ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void main()
{
    char **arr = (char **)malloc(MAX * sizeof(char *));
    int i, j, k, l, n = 0, m = 0;

    // Reading the text file
    FILE *fp = fopen("text.txt", "r");
    if (fp)
    {
        char line[MAX];
        while (fgets(line, MAX, fp) != NULL)
        {
            // Splitting the line into words
            char *word = strtok(line, " ");
            while (word)
            {
                // Adding the word to the array
                arr[n++] = strdup(word);
                word = strtok(NULL, " ");
            }
        }
        fclose(fp);
    }

    // Counting the occurrences of each word
    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n && arr[i] == arr[j]; j++)
        {
            l = 0;
            for (k = 0; k < m && arr[i] == arr[k]; k++)
            {
                l++;
            }
            if (l > 1)
            {
                printf("%s occurs %d times\n", arr[i], l);
            }
        }
    }

    // Freeing the memory
    free(arr);

    return 0;
}