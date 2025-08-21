//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void word_frequency(char *str)
{
    int i, j, word_count = 0, char_count = 0;
    char **words = NULL;
    char **chars = NULL;

    words = malloc(sizeof(char *) * 100);
    chars = malloc(sizeof(char *) * 100);

    // Split the text into words
    char *word = strtok(str, " ");
    while (word)
    {
        words[word_count++] = strdup(word);
        word = strtok(NULL, " ");
    }

    // Count the characters in each word
    for (i = 0; i < word_count; i++)
    {
        chars[char_count++] = words[i];
        for (j = 0; words[i][j] != '\0'; j++)
        {
            chars[char_count++] = words[i][j];
        }
    }

    // Calculate word frequency
    int word_frequency[word_count];
    for (i = 0; i < word_count; i++)
    {
        word_frequency[i] = 0;
        for (j = 0; chars[j] != NULL; j++)
        {
            if (strcmp(words[i], chars[j]) == 0)
            {
                word_frequency[i]++;
            }
        }
    }

    // Print the word frequency
    for (i = 0; i < word_count; i++)
    {
        printf("%s occurs %d times.\n", words[i], word_frequency[i]);
    }

    free(words);
    free(chars);
}

int main()
{
    char str[] = "The quick brown fox jumps over the lazy dog.";
    word_frequency(str);

    return 0;
}