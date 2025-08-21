//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 1024

char **allocate_memory(int size)
{
    char **ptr = (char **)malloc(size * sizeof(char *));
    if (ptr == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < size; i++)
    {
        ptr[i] = (char *)malloc(MAX_SIZE * sizeof(char));
        if (ptr[i] == NULL)
        {
            return NULL;
        }
    }

    return ptr;
}

int main()
{
    char **data = allocate_memory(10);
    data[0] = "I am happy today.";
    data[1] = "The weather is beautiful.";
    data[2] = "I am sad today.";
    data[3] = "The world is a mess.";

    for (int i = 0; i < 4; i++)
    {
        sentiment_analysis(data[i]);
    }

    return 0;
}

void sentiment_analysis(char *sentence)
{
    int positive_words = count_positive_words(sentence);
    int negative_words = count_negative_words(sentence);

    if (positive_words > negative_words)
    {
        printf("Sentiment: Positive\n");
    }
    else
    {
        printf("Sentiment: Negative\n");
    }
}

int count_positive_words(char *sentence)
{
    char *positive_words[] = {"happy", "beautiful", "good", "joyful", "fortunate"};
    int num_positive_words = 5;

    for (int i = 0; i < num_positive_words; i++)
    {
        if (strstr(sentence, positive_words[i]) != NULL)
        {
            return 1;
        }
    }

    return 0;
}

int count_negative_words(char *sentence)
{
    char *negative_words[] = {"sad", "angry", "hateful", "depressed", "fearful"};
    int num_negative_words = 5;

    for (int i = 0; i < num_negative_words; i++)
    {
        if (strstr(sentence, negative_words[i]) != NULL)
        {
            return 1;
        }
    }

    return 0;
}