//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <string.h>

#define MAX_SENTIMENT_LENGTH 256

int sentiment_analysis(char *sentence)
{
    int sentiment_score = 0;
    char *words[MAX_SENTIMENT_LENGTH];
    char *punctuations = "!.?,:;()[]{}\n";
    int i, j;

    // Tokenize the sentence
    words[0] = strtok(sentence, punctuations);
    i = 1;
    while (words[i - 1] != NULL)
    {
        words[i] = strtok(NULL, punctuations);
        i++;
    }

    // Analyze each word
    for (j = 0; words[j] != NULL; j++)
    {
        if (strcmp(words[j], "good") == 0)
            sentiment_score++;
        else if (strcmp(words[j], "bad") == 0)
            sentiment_score--;
    }

    return sentiment_score;
}

int main()
{
    char sentence[MAX_SENTIMENT_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTIMENT_LENGTH, stdin);

    int sentiment_score = sentiment_analysis(sentence);

    if (sentiment_score > 0)
    {
        printf("Sentiment: Positive\n");
    } else if (sentiment_score < 0)
    {
        printf("Sentiment: Negative\n");
    } else
    {
        printf("Sentiment: Neutral\n");
    }

    return 0;
}