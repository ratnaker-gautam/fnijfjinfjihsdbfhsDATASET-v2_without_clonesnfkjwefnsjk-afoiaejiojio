//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    char *str = "The quick brown fox jumps over the lazy dog.";
    int i, j, k, l, word_count = 0;
    char **words;
    char **word_freq;

    words = malloc(100 * sizeof(char *));
    word_freq = malloc(100 * sizeof(char *));

    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == ' ' || str[i] == '\n' || str[i] == '\t')
        {
            words[word_count] = malloc(20 * sizeof(char));
            word_count++;
        }

        strcpy(words[word_count - 1], str + i);
    }

    word_count = 0;

    for (i = 0; words[i] != NULL; i++)
    {
        word_freq[word_count] = malloc(20 * sizeof(char));
        word_count++;

        for (j = 0; words[i][j] != '\0'; j++)
        {
            int word_length = 0;

            for (k = 0; words[i][k] != '\0'; k++)
            {
                if (words[i][k] == words[i][j])
                {
                    word_length++;
                }
            }

            sprintf(word_freq[word_count - 1], "%s: %d", words[i], word_length);
        }
    }

    printf("Word Frequency:\n");

    for (i = 0; word_freq[i] != NULL; i++)
    {
        printf("%s\n", word_freq[i]);
    }

    free(words);
    free(word_freq);

    return 0;
}