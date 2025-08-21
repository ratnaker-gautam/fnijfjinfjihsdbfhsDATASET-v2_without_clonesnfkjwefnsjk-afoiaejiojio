//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 100

void sentiment_analysis(char *text)
{
    char sentiment[MAX];
    int i, count = 0, positive = 0, negative = 0;
    float score;

    for (i = 0; text[i] != '\0'; i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
        {
            count++;
        }
        if (text[i] == 'p' || text[i] == 'P')
        {
            positive++;
        }
        if (text[i] == 'n' || text[i] == 'N')
        {
            negative++;
        }
    }

    score = (positive - negative) / count;
    sentiment[0] = score * 100 + '%';

    if (score >= 50)
    {
        sentiment[1] = 'Positive';
    }
    else
    {
        sentiment[1] = 'Negative';
    }

    printf("Sentiment analysis:\n");
    printf("Text: %s\n", text);
    printf("Sentiment: %s\n", sentiment);
    printf("Score: %.2f%%\n", score);
}

int main()
{
    char text[MAX] = "I am happy and excited about this project.";
    sentiment_analysis(text);

    return 0;
}