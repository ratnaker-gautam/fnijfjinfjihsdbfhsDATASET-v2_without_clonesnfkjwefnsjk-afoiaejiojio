//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove duplicate words from a string
char *remove_duplicate_words(char *str)
{
    int i, j;
    char *new_str = (char *)malloc(strlen(str) + 1);
    char *words[100];
    int num_words = 0;

    // Split the string into words
    char *token = strtok(str, " ");
    while (token != NULL)
    {
        words[num_words++] = token;
        token = strtok(NULL, " ");
    }

    // Remove duplicate words
    for (i = 0; i < num_words; i++)
    {
        for (j = i + 1; j < num_words; j++)
        {
            if (strcmp(words[i], words[j]) == 0)
            {
                words[j] = NULL;
            }
        }
    }

    // Create the new string
    i = 0;
    while (i < num_words)
    {
        if (words[i] != NULL)
        {
            strcat(new_str, words[i]);
            strcat(new_str, " ");
        }
        i++;
    }

    return new_str;
}

// Function to summarize a text
char *summarize_text(char *text, int max_length)
{
    char *summary = (char *)malloc(max_length + 1);
    char *sentences[100];
    int num_sentences = 0;

    // Split the text into sentences
    char *sentence = strtok(text, ".");
    while (sentence != NULL)
    {
        sentences[num_sentences++] = sentence;
        sentence = strtok(NULL, ".");
    }

    // Remove duplicate sentences
    for (int i = 0; i < num_sentences; i++)
    {
        for (int j = i + 1; j < num_sentences; j++)
        {
            if (strcmp(sentences[i], sentences[j]) == 0)
            {
                sentences[j] = NULL;
            }
        }
    }

    // Create the summary
    int i = 0;
    while (i < num_sentences)
    {
        if (sentences[i] != NULL)
        {
            strcat(summary, sentences[i]);
            strcat(summary, ". ");
        }
        i++;
    }

    // Remove the last period
    summary[strlen(summary) - 2] = '\0';

    // Return the summary
    return summary;
}

int main()
{
    char *text = "The quick brown fox jumped over the lazy dog. The dog was very lazy. The fox was very quick. The dog was very lazy. The fox was very quick. The dog was very lazy. The fox was very quick. The dog was very lazy. The fox was very quick. The dog was very lazy. The fox was very quick.";
    int max_length = 100;
    char *summary = summarize_text(text, max_length);
    printf("Summary: %s\n", summary);
    return 0;
}