//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: synchronous
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1024

int main()
{
    char text[] = "This is a sample text with many words. The quick brown fox jumps over the lazy dog. Many words are repeated in this text. Some words are unique to this text.";

    char words[MAX_WORDS][256];
    int word_count = 0;

    // Tokenize the text into words
    char *token = strtok(text, " ");
    while (token)
    {
        int i = 0;
        for (char *w = words[word_count]; i < MAX_WORDS && w[0] != '\0'; i++)
        {
            if (strcmp(w, token) == 0)
            {
                break;
            }
            w++;
        }

        if (i == MAX_WORDS)
        {
            strcpy(words[word_count], token);
            word_count++;
        }
        token = strtok(NULL, " ");
    }

    // Count the frequency of each word
    int word_frequency[word_count];
    for (int i = 0; i < word_count; i++)
    {
        word_frequency[i] = 1;
        for (int j = 0; j < word_count; j++)
        {
            if (i != j && strcmp(words[i], words[j]) == 0)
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

    return 0;
}