//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char text[1000];
    printf("Enter text: ");
    fgets(text, 1000, stdin);

    int sentiment_score = sentiment_analysis(text);

    if (sentiment_score > 0)
    {
        printf("Text is positive.\n");
    }
    else if (sentiment_score < 0)
    {
        printf("Text is negative.\n");
    }
    else
    {
        printf("Text is neutral.\n");
    }

    return 0;
}

int sentiment_analysis(char *text)
{
    int positive_words = count_positive_words(text);
    int negative_words = count_negative_words(text);

    return positive_words - negative_words;
}

int count_positive_words(char *text)
{
    char *positive_words[] = {"happy", "joy", "glad", "good", "excellent", "marvelous"};

    int i = 0;
    int count = 0;

    for (i = 0; i < 6; i++)
    {
        if (strstr(text, positive_words[i]) != NULL)
        {
            count++;
        }
    }

    return count;
}

int count_negative_words(char *text)
{
    char *negative_words[] = {"sad", "angry", "hate", "terrible", "awful", "disgusting"};

    int i = 0;
    int count = 0;

    for (i = 0; i < 6; i++)
    {
        if (strstr(text, negative_words[i]) != NULL)
        {
            count++;
        }
    }

    return count;
}