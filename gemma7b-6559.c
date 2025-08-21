//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 1024

int sentiment_analysis(char *sentence)
{
    int sentiment_score = 0;
    char *words[MAX_SENTENCE_LENGTH];
    char *stop_words[] = {"the", "a", "an", "of", "to", "in", "that", "for", "in", "with", "by", "from", "at", "about", "over"};
    int i = 0, j = 0, k = 0;

    // Tokenize the sentence
    words[i] = strtok(sentence, " ");
    while (words[i] != NULL)
    {
        i++;
        words[i] = strtok(NULL, " ");
    }

    // Remove stop words
    for (j = 0; j < i; j++)
    {
        for (k = 0; k < sizeof(stop_words) / sizeof(char *); k++)
        {
            if (strcmp(words[j], stop_words[k]) == 0)
            {
                words[j] = NULL;
            }
        }
    }

    // Calculate sentiment score
    for (j = 0; words[j] != NULL; j++)
    {
        if (words[j][0] >= 'a' && words[j][0] <= 'z')
        {
            sentiment_score++;
        }
    }

    return sentiment_score;
}

int main()
{
    char sentence[MAX_SENTENCE_LENGTH] = "I am happy and you are too!";
    int sentiment_score = sentiment_analysis(sentence);

    printf("The sentiment score for the sentence: '%s' is %d.\n", sentence, sentiment_score);

    return 0;
}