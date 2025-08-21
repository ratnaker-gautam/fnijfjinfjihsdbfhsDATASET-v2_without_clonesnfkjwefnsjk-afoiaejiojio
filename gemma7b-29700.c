//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 1000

int main()
{
    char text[MAX_WORDS];
    char words[MAX_WORDS][MAX_WORDS];
    int numWords = 0;

    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token)
    {
        strcpy(words[numWords], token);
        numWords++;
        token = strtok(NULL, " ");
    }

    // Calculate the sentiment of each word
    int sentiment[numWords];
    for (int i = 0; i < numWords; i++)
    {
        sentiment[i] = calculateSentiment(words[i]);
    }

    // Print the sentiment of each word
    for (int i = 0; i < numWords; i++)
    {
        printf("%s: %d\n", words[i], sentiment[i]);
    }

    return 0;
}

int calculateSentiment(char *word)
{
    int sentiment = 0;
    if (strcmp(word, "happy") == 0)
    {
        sentiment = 1;
    }
    else if (strcmp(word, "sad") == 0)
    {
        sentiment = -1;
    }
    else if (strcmp(word, "neutral") == 0)
    {
        sentiment = 0;
    }
    return sentiment;
}