//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

int main()
{
    char str1[] = "Montague and Capulet, two star-crossed lovers from feuding families, whose forbidden love knows no bounds.";
    char str2[] = "A Midsummer Night's Dream, where love takes flight and imagination blossoms.";

    int i, j, k, count = 0, word_count = 0;
    char **word_list = NULL;

    // Allocate memory for the word list
    word_list = (char**)malloc(MAX * sizeof(char*));

    // Tokenize the two strings
    char *token1 = strtok(str1, " ");
    char *token2 = strtok(str2, " ");

    // Count the number of words in each string
    while (token1)
    {
        word_count++;
        token1 = strtok(NULL, " ");
    }

    while (token2)
    {
        word_count++;
        token2 = strtok(NULL, " ");
    }

    // Create the word list
    word_list = (char**)malloc(word_count * sizeof(char*));

    // Insert the words into the list
    token1 = strtok(str1, " ");
    k = 0;
    while (token1)
    {
        word_list[k++] = token1;
        token1 = strtok(NULL, " ");
    }

    token2 = strtok(str2, " ");
    while (token2)
    {
        word_list[k++] = token2;
        token2 = strtok(NULL, " ");
    }

    // Count the frequency of each word
    for (i = 0; i < word_count; i++)
    {
        for (j = 0; j < word_count; j++)
        {
            if (strcmp(word_list[i], word_list[j]) == 0)
            {
                count++;
            }
        }
        printf("%s occurs %d times.\n", word_list[i], count);
        count = 0;
    }

    // Free the allocated memory
    free(word_list);

    return 0;
}