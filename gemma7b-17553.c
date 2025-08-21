//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100

int main()
{
    char text[MAX_WORDS];
    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    char *words[MAX_WORDS];
    int num_words = tokenize(text, words);

    int sentiment = analyzeSentiment(words, num_words);

    switch (sentiment)
    {
        case 0:
            printf("Neutral\n");
            break;
        case 1:
            printf("Positive\n");
            break;
        case -1:
            printf("Negative\n");
            break;
    }

    return 0;
}

int tokenize(char *text, char **words)
{
    int num_words = 0;
    char *word = strtok(text, " ");

    while (word)
    {
        words[num_words++] = word;
        word = strtok(NULL, " ");
    }

    return num_words;
}

int analyzeSentiment(char **words, int num_words)
{
    int sentiment = 0;
    for (int i = 0; i < num_words; i++)
    {
        char *word = words[i];

        if (wordContainsPositive(word) || wordContainsNegative(word))
        {
            sentiment++;
        }
    }

    return sentiment;
}

int wordContainsPositive(char *word)
{
    char *positive_words[] = {"happy", "joy", "good", "great", "excellent"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, positive_words[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

int wordContainsNegative(char *word)
{
    char *negative_words[] = {"sad", "angry", "bad", "terrible", "awful"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, negative_words[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}