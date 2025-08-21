//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: standalone
#include <stdio.h>
#include <string.h>

void word_frequency(char *str)
{
    char **words = NULL;
    int words_count = 0;
    char word[20];

    // Tokenize the string
    words = strtok(str, " ");

    // Count the number of words
    while (words[words_count] != NULL)
    {
        words_count++;
    }

    // Allocate memory for word frequency
    words = realloc(words, words_count * sizeof(char *));

    // Store the words and their frequency
    for (int i = 0; i < words_count; i++)
    {
        strcpy(word, words[i]);
        int word_frequency = 0;
        for (int j = 0; j < words_count; j++)
        {
            if (strcmp(word, words[j]) == 0)
            {
                word_frequency++;
            }
        }
        words[i] = malloc(20 * sizeof(char));
        sprintf(words[i], "%s: %d", word, word_frequency);
    }

    // Print the word frequency
    for (int i = 0; i < words_count; i++)
    {
        printf("%s\n", words[i]);
    }
}

int main()
{
    char str[] = "This is a sample text. The quick brown fox jumps over the lazy dog.";
    word_frequency(str);

    return 0;
}