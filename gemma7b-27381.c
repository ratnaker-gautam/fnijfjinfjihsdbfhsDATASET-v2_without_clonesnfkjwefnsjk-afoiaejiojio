//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 256

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];
    int sentiment_score = 0;
    int word_count = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Calculate word count
    word_count = count_words(sentence);

    // Calculate sentiment score
    sentiment_score = calculate_sentiment(sentence);

    // Display sentiment score
    printf("Sentiment score: %d", sentiment_score);

    return 0;
}

int count_words(char *sentence)
{
    int word_count = 0;
    char *word = NULL;

    word = strtok(sentence, " ");

    while (word)
    {
        word_count++;
        word = strtok(NULL, " ");
    }

    return word_count;
}

int calculate_sentiment(char *sentence)
{
    int sentiment_score = 0;
    char *word = NULL;

    word = strtok(sentence, " ");

    while (word)
    {
        int sentiment = get_sentiment(word);
        sentiment_score += sentiment;
        word = strtok(NULL, " ");
    }

    return sentiment_score;
}

int get_sentiment(char *word)
{
    int sentiment = 0;

    if (strcmp(word, "happy") == 0)
    {
        sentiment = 3;
    }
    else if (strcmp(word, "sad") == 0)
    {
        sentiment = -3;
    }
    else if (strcmp(word, "neutral") == 0)
    {
        sentiment = 0;
    }

    return sentiment;
}