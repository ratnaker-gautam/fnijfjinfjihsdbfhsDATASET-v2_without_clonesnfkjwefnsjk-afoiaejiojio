//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence)
{
    int positive_words = 0;
    int negative_words = 0;
    char *words[] = {"happy", "joy", "good", "excellent", "pleasant", "positive", "fortunate", "optimistic", "bright", "pleased"};
    char *negatives[] = {"sad", "sadness", "bad", "terrible", "awful", "disappointed", "frustrated", "gloomy", "depressed", "angry"};

    for (int i = 0; i < 10; i++)
    {
        if (strstr(sentence, words[i]))
        {
            positive_words++;
        }
    }

    for (int i = 0; i < 10; i++)
    {
        if (strstr(sentence, negatives[i]))
        {
            negative_words++;
        }
    }

    int sentiment = (positive_words - negative_words) / 2;

    return sentiment;
}

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment = sentiment_analysis(sentence);

    switch (sentiment)
    {
        case 0:
            printf("Neutral sentiment\n");
            break;
        case 1:
            printf("Positive sentiment\n");
            break;
        case -1:
            printf("Negative sentiment\n");
            break;
    }

    return 0;
}