//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10

void analyze_sentence(char *sentence)
{
    char **words = NULL;
    int num_words = 0;

    // Tokenize the sentence into words
    words = str_split(sentence, &num_words);

    // Analyze the words for spam-related keywords
    for (int i = 0; i < num_words; i++)
    {
        if (word_is_spam(words[i]))
        {
            printf("Word %s is a spam word.\n", words[i]);
        }
    }

    // Free the memory allocated for words
    free(words);
}

int main()
{
    char sentence[] = "This sentence has many spam words, such as buy, free, miracle, and offer.";

    analyze_sentence(sentence);

    return 0;
}

void str_split(char *sentence, int *num_words)
{
    char **words = NULL;
    int i = 0;

    *num_words = 0;

    // Allocate memory for words
    words = malloc(MAX_WORDS * sizeof(char *));

    // Tokenize the sentence into words
    char *word = strtok(sentence, " ");
    while (word)
    {
        words[*num_words] = strdup(word);
        (*num_words)++;
        word = strtok(NULL, " ");
    }

    // Return the words
    return words;
}

int word_is_spam(char *word)
{
    char *spam_words[] = {"buy", "free", "miracle", "offer", "lottery"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, spam_words[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}