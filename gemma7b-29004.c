//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 200

int sentiment_analysis(char *sentence)
{
    int positive_words = 0;
    int negative_words = 0;
    char *positive_words_list[] = {"happy", "joy", "good", "excellent", "great", "wonderful"};
    char *negative_words_list[] = {"sad", "angry", "bad", "terrible", "awful", "horrible"};

    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++)
    {
        if (sentence[i] == '\0')
        {
            break;
        }

        for (int j = 0; j < 6; j++)
        {
            if (strcmp(sentence + i, positive_words_list[j]) == 0)
            {
                positive_words++;
            }
            else if (strcmp(sentence + i, negative_words_list[j]) == 0)
            {
                negative_words++;
            }
        }
    }

    if (positive_words > negative_words)
    {
        return 1;
    }
    else
    {
        return -1;
    }
}

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment = sentiment_analysis(sentence);

    if (sentiment == 1)
    {
        printf("The sentence is positive.\n");
    }
    else if (sentiment == -1)
    {
        printf("The sentence is negative.\n");
    }
    else
    {
        printf("The sentence is neutral.\n");
    }

    return 0;
}