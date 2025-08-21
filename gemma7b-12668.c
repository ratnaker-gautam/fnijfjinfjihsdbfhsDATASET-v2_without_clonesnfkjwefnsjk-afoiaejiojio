//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTIMENT_WORDS 100

typedef struct SentimentWord
{
    char *word;
    int sentiment;
} SentimentWord;

SentimentWord sentimentWords[MAX_SENTIMENT_WORDS];

void initializeSentimentWords()
{
    int i = 0;
    for (i = 0; i < MAX_SENTIMENT_WORDS; i++)
    {
        sentimentWords[i].word = NULL;
        sentimentWords[i].sentiment = 0;
    }
}

void addSentimentWord(char *word, int sentiment)
{
    int i = 0;
    for (i = 0; i < MAX_SENTIMENT_WORDS; i++)
    {
        if (sentimentWords[i].word == NULL)
        {
            sentimentWords[i].word = strdup(word);
            sentimentWords[i].sentiment = sentiment;
            return;
        }
    }

    // If no space, allocate more memory
    initializeSentimentWords();
    addSentimentWord(word, sentiment);
}

int getSentimentForWord(char *word)
{
    int i = 0;
    for (i = 0; i < MAX_SENTIMENT_WORDS; i++)
    {
        if (sentimentWords[i].word != NULL && strcmp(sentimentWords[i].word, word) == 0)
        {
            return sentimentWords[i].sentiment;
        }
    }

    return 0;
}

int main()
{
    initializeSentimentWords();
    addSentimentWord("happy", 1);
    addSentimentWord("sad", -1);
    addSentimentWord("angry", -2);
    addSentimentWord("excited", 2);

    printf("Sentiment for the word 'happy': %d\n", getSentimentForWord("happy"));
    printf("Sentiment for the word 'sad': %d\n", getSentimentForWord("sad"));
    printf("Sentiment for the word 'angry': %d\n", getSentimentForWord("angry"));

    return 0;
}