//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int sentiment_analysis(char *text)
{
    int positive = 0, negative = 0, neutral = 0;
    char *words[] = {"good", "excellent", "great", "fine", "bad", "poor", "awful", "terrible"};

    for (int i = 0; i < 8; i++)
    {
        if (strstr(text, words[i]) != NULL)
        {
            if (strcmp(words[i], "good") == 0 || strcmp(words[i], "excellent") == 0 || strcmp(words[i], "great") == 0)
            {
                positive++;
            }
            else
            {
                negative++;
            }
        }
    }

    neutral = 100 - positive - negative;

    return positive - negative;
}

int main()
{
    char text[] = "The movie was excellent, the acting was great, and the story was very engaging.";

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