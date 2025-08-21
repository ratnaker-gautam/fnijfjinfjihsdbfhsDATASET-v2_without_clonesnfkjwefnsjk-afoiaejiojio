//Gemma-7B DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void analyze_text(char *text)
{
    int length = strlen(text);
    int word_count = 0;
    char **words = NULL;

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token)
    {
        words = realloc(words, (word_count + 1) * sizeof(char *));
        words[word_count++] = token;
        token = strtok(NULL, " ");
    }

    // Calculate the word frequency
    int word_frequency[word_count];
    for (int i = 0; i < word_count; i++)
    {
        word_frequency[i] = 0;
        for (int j = 0; j < length; j++)
        {
            if (strcmp(words[i], text[j]) == 0)
            {
                word_frequency[i]++;
            }
        }
    }

    // Print the word frequency
    for (int i = 0; i < word_count; i++)
    {
        printf("%s: %d\n", words[i], word_frequency[i]);
    }

    // Free the memory
    free(words);
    free(word_frequency);
}

int main()
{
    char *text = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";

    analyze_text(text);

    return 0;
}