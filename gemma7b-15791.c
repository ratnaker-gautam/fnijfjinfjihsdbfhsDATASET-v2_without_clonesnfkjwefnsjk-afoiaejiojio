//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 255

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_SENTENCE_LENGTH];
    int numWords = 0;
    int sentiment = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Tokenize the sentence
    char *token = strtok(sentence, " ");
    while (token)
    {
        strcpy(words[numWords], token);
        numWords++;
        token = strtok(NULL, " ");
    }

    // Calculate sentiment
    for (int i = 0; i < numWords; i++)
    {
        sentiment += calculateSentiment(words[i]);
    }

    // Print the sentiment
    printf("The sentiment of the sentence is: %d\n", sentiment);

    return 0;
}

int calculateSentiment(char *word)
{
    int sentiment = 0;
    char *positiveWords[] = {"happy", "joy", "love", "good", "excellent", "wonderful"};
    char *negativeWords[] = {"sad", "angry", "hate", "terrible", "awful", "bad"};

    for (int i = 0; i < sizeof(positiveWords) / sizeof(char *); i++)
    {
        if (strcmp(word, positiveWords[i]) == 0)
        {
            sentiment++;
        }
    }

    for (int i = 0; i < sizeof(negativeWords) / sizeof(char *); i++)
    {
        if (strcmp(word, negativeWords[i]) == 0)
        {
            sentiment--;
        }
    }

    return sentiment;
}