//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int sentiment_analysis(char *text)
{
    int positive_words = 0;
    int negative_words = 0;
    char *positive_words_list[] = {"happy", "joy", "good", "excellent", "great"};
    char *negative_words_list[] = {"sad", "angry", "bad", "terrible", "awful"};

    for (int i = 0; i < 5; i++)
    {
        if (strstr(text, positive_words_list[i]) != NULL)
        {
            positive_words++;
        }
    }

    for (int i = 0; i < 5; i++)
    {
        if (strstr(text, negative_words_list[i]) != NULL)
        {
            negative_words++;
        }
    }

    return (positive_words - negative_words) * 2;
}

int main()
{
    char text[] = "I am happy, but I am also sad. I am angry, but I am trying to be good.";
    int sentiment = sentiment_analysis(text);

    if (sentiment > 0)
    {
        printf("The text has a positive sentiment.\n");
    }
    else if (sentiment < 0)
    {
        printf("The text has a negative sentiment.\n");
    }
    else
    {
        printf("The text has a neutral sentiment.\n");
    }

    return 0;
}