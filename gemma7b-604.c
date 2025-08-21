//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    char text[] = "I am shocked by the state of the world!";
    int sentiment = sentiment_analysis(text);
    printf("The sentiment of the text is: %d\n", sentiment);

    return 0;
}

int sentiment_analysis(char *text)
{
    int positive_words = count_positive_words(text);
    int negative_words = count_negative_words(text);
    int overall_sentiment = calculate_sentiment(positive_words, negative_words);

    return overall_sentiment;
}

int count_positive_words(char *text)
{
    char *positive_words[] = {"happy", "joy", "love", "good", "excellent"};
    int num_positive_words = 0;

    for (int i = 0; i < 5; i++)
    {
        if (strstr(text, positive_words[i]) != NULL)
        {
            num_positive_words++;
        }
    }

    return num_positive_words;
}

int count_negative_words(char *text)
{
    char *negative_words[] = {"sad", "angry", "hate", "fear", "terrible"};
    int num_negative_words = 0;

    for (int i = 0; i < 5; i++)
    {
        if (strstr(text, negative_words[i]) != NULL)
        {
            num_negative_words++;
        }
    }

    return num_negative_words;
}

int calculate_sentiment(int positive_words, int negative_words)
{
    int overall_sentiment = 0;

    if (positive_words > negative_words)
    {
        overall_sentiment = 1;
    }
    else if (negative_words > positive_words)
    {
        overall_sentiment = -1;
    }
    else
    {
        overall_sentiment = 0;
    }

    return overall_sentiment;
}