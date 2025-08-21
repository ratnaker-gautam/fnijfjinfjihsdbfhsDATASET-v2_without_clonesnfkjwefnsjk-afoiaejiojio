//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void text_summarizer(char **text)
{
    int text_length = strlen(*text);
    char **words = malloc(text_length * sizeof(char *));
    char *buffer = malloc(MAX_BUFFER_SIZE * sizeof(char));

    // Tokenize the text into words
    char *word = strtok(*text, " ");
    int i = 0;
    while (word)
    {
        words[i++] = word;
        word = strtok(NULL, " ");
    }

    // Create a frequency table of words
    int word_frequency[MAX_BUFFER_SIZE] = {0};
    for (i = 0; i < text_length; i++)
    {
        char word = text[i];
        word_frequency[word]++;
    }

    // Find the most frequent words
    char most_frequent_words[MAX_BUFFER_SIZE] = "";
    int j = 0;
    for (i = 0; i < MAX_BUFFER_SIZE; i++)
    {
        if (word_frequency[i] > 0)
        {
            sprintf(most_frequent_words + j, " %s ", words[i]);
            j++;
        }
    }

    // Print the most frequent words
    printf("Most frequent words:\n");
    printf("%s\n", most_frequent_words);

    // Free memory
    free(words);
    free(buffer);
}

int main()
{
    char *text = "This is a sample text. It has many words. Some words are repeated. The most frequent words are the, is, and a. These words appear many times in the text.";

    text_summarizer(&text);

    return 0;
}