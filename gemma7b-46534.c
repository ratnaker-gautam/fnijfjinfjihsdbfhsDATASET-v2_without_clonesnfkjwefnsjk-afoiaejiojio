//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int sentiment_analysis(char *text)
{
    int positive_words = 0;
    int negative_words = 0;
    char *positive_words_list[] = {"happy", "joy", "good", "excellent", "wonderful"};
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

    if (positive_words > negative_words)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int main()
{
    char text[] = "I am happy today. The weather is beautiful.";
    int sentiment = sentiment_analysis(text);

    if (sentiment == 1)
    {
        printf("The text is positive.\n");
    }
    else
    {
        printf("The text is negative.\n");
    }

    return 0;
}