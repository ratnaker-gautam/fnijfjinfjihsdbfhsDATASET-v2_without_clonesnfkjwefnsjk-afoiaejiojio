//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTIMENT_LENGTH 256

int sentiment_analysis(char *sentence)
{
    int sentiment_score = 0;
    char *words = sentence;
    char *word;

    // Iterate over the sentence to find words
    while ((word = strchr(words, ' ')) != NULL)
    {
        // Remove stop words and punctuation
        if (strcmp(word, "the") == 0 || strcmp(word, "a") == 0 || strcmp(word, "an") == 0)
        {
            continue;
        }

        // Check if the word is positive or negative
        if (strcmp(word, "good") == 0 || strcmp(word, "excellent") == 0)
        {
            sentiment_score++;
        }
        else if (strcmp(word, "bad") == 0 || strcmp(word, "poor") == 0)
        {
            sentiment_score--;
        }
    }

    return sentiment_score;
}

int main()
{
    char sentence[MAX_SENTIMENT_LENGTH];

    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTIMENT_LENGTH, stdin);

    // Analyze the sentiment of the sentence
    int sentiment_score = sentiment_analysis(sentence);

    // Print the sentiment score
    if (sentiment_score > 0)
    {
        printf("The sentiment of the sentence is positive.\n");
    }
    else if (sentiment_score < 0)
    {
        printf("The sentiment of the sentence is negative.\n");
    }
    else
    {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}