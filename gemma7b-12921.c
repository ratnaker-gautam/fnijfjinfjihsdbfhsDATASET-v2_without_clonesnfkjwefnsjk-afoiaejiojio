//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>

int main()
{
    char sentiment[200] = "I am happy today. The sun is shining, and the flowers are blooming. Everything is perfect.";

    int sentiment_score = analyze_sentiment(sentiment);

    printf("The sentiment score is: %d", sentiment_score);

    return 0;
}

int analyze_sentiment(char *sentiment)
{
    int positive_words = count_positive_words(sentiment);
    int negative_words = count_negative_words(sentiment);

    return (positive_words - negative_words) * 2;
}

int count_positive_words(char *sentiment)
{
    char *positive_words[] = {"happy", "sunshine", "perfect", "blooming"};

    int i = 0;
    int count = 0;

    for (i = 0; i < 4; i++)
    {
        if (strstr(sentiment, positive_words[i]) != NULL)
        {
            count++;
        }
    }

    return count;
}

int count_negative_words(char *sentiment)
{
    char *negative_words[] = {"sad", "angry", "depressed"};

    int i = 0;
    int count = 0;

    for (i = 0; i < 3; i++)
    {
        if (strstr(sentiment, negative_words[i]) != NULL)
        {
            count++;
        }
    }

    return count;
}