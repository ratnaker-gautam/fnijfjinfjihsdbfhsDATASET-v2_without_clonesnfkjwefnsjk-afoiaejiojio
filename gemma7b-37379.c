//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000

char *word_list[MAX_WORDS];

int word_count = 0;

void analyze_sentiment(char *text)
{
    char *words = text;
    char *word;

    // Tokenize the text
    word = strtok(words, " \t\n");

    // Create a list of words
    while (word)
    {
        word_list[word_count++] = strdup(word);
        word = strtok(NULL, " \t\n");
    }

    // Analyze the sentiment of each word
    for (int i = 0; i < word_count; i++)
    {
        // Remove punctuation and convert to lowercase
        char *clean_word = strchr(word_list[i], '.') ? strchr(word_list[i], '.') : word_list[i];
        clean_word = tolower(clean_word);

        // Assign a sentiment score
        int sentiment_score = 0;
        if (strcmp(clean_word, "happy") == 0)
        {
            sentiment_score = 5;
        }
        else if (strcmp(clean_word, "sad") == 0)
        {
            sentiment_score = -5;
        }
        else if (strcmp(clean_word, "angry") == 0)
        {
            sentiment_score = -3;
        }
        else if (strcmp(clean_word, "excited") == 0)
        {
            sentiment_score = 3;
        }

        // Print the sentiment score
        printf("%s: %d\n", word_list[i], sentiment_score);
    }
}

int main()
{
    analyze_sentiment("I am happy today.");
    analyze_sentiment("I am sad today.");
    analyze_sentiment("I am angry today.");
    analyze_sentiment("I am excited today.");

    return 0;
}