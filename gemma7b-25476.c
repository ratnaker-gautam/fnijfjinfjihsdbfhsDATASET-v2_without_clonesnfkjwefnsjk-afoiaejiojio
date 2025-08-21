//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char str[] = "The quick brown fox jumps over the lazy dog.";
    int i, j, word_count = 0, char_count = 0;
    char **word_list = NULL;

    // Calculate the number of words in the string
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == ' ' && str[i - 1] != ' ')
        {
            word_count++;
        }
    }

    // Allocate memory for the word list
    word_list = (char **)malloc(word_count * sizeof(char *));

    // Extract the words from the string and store them in the word list
    i = 0;
    for (j = 0; str[j] != '\0'; j++)
    {
        if (str[j] == ' ' && str[j - 1] != ' ')
        {
            word_list[i] = (char *)malloc((strlen(str) - j) * sizeof(char));
            strcpy(word_list[i], str + j);
            i++;
        }
    }

    // Calculate the character count for each word
    for (i = 0; i < word_count; i++)
    {
        char_count = 0;
        for (j = 0; word_list[i][j] != '\0'; j++)
        {
            char_count++;
        }
        printf("%s has %d characters.\n", word_list[i], char_count);
    }

    // Free the allocated memory
    for (i = 0; i < word_count; i++)
    {
        free(word_list[i]);
    }
    free(word_list);

    return 0;
}