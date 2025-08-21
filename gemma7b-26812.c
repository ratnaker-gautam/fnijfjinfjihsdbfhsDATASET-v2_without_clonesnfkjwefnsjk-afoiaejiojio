//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 1024

int main()
{
    char text[MAX_SIZE];
    printf("Enter text: ");
    fgets(text, MAX_SIZE, stdin);

    int sentiment = sentiment_analysis(text);

    if (sentiment == 0)
    {
        printf("Neutral\n");
    }
    else if (sentiment == 1)
    {
        printf("Positive\n");
    }
    else if (sentiment == -1)
    {
        printf("Negative\n");
    }

    return 0;
}

int sentiment_analysis(char *text)
{
    int positive_words = count_positive_words(text);
    int negative_words = count_negative_words(text);

    if (positive_words > negative_words)
    {
        return 1;
    }
    else if (negative_words > positive_words)
    {
        return -1;
    }
    else
    {
        return 0;
    }
}

int count_positive_words(char *text)
{
    char *positive_words[] = {"happy", "joy", "good", "excellent", "great", "wonderful"};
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
    char *negative_words[] = {"sad", "angry", "bad", "terrible", "awful", "hate"};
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