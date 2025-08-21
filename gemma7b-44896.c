//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1024

int sentiment_analysis(char *sentence)
{
    int sentiment = 0;
    char *words = NULL;
    char *word = NULL;

    // Tokenize the sentence into words
    words = strtok(sentence, " ");

    // Iterate over the words and count the positive and negative words
    while (word = strtok(words, " "))
    {
        // Positive words
        if (strcmp(word, "happy") == 0 || strcmp(word, "good") == 0 || strcmp(word, "excellent") == 0)
        {
            sentiment++;
        }

        // Negative words
        else if (strcmp(word, "sad") == 0 || strcmp(word, "bad") == 0 || strcmp(word, "terrible") == 0)
        {
            sentiment--;
        }
    }

    // Return the sentiment score
    return sentiment;
}

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];

    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Analyze the sentiment of the sentence
    int sentiment = sentiment_analysis(sentence);

    // Print the sentiment score
    if (sentiment > 0)
    {
        printf("The sentence is positive.\n");
    }
    else if (sentiment < 0)
    {
        printf("The sentence is negative.\n");
    }
    else
    {
        printf("The sentence is neutral.\n");
    }

    return 0;
}