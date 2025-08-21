//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 1024

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment = analyze_sentiment(sentence);

    switch (sentiment)
    {
        case 0:
            printf("Neutral sentiment.\n");
            break;
        case 1:
            printf("Positive sentiment.\n");
            break;
        case -1:
            printf("Negative sentiment.\n");
            break;
    }

    return 0;
}

int analyze_sentiment(char *sentence)
{
    // Count the number of words in the sentence.
    int num_words = count_words(sentence);

    // If the number of words is less than 5, return neutral sentiment.
    if (num_words < 5)
    {
        return 0;
    }

    // Calculate the sentiment score.
    int sentiment_score = calculate_sentiment_score(sentence);

    // Return the sentiment score.
    return sentiment_score;
}

int count_words(char *sentence)
{
    int num_words = 0;
    char *word = strtok(sentence, " ");

    while (word)
    {
        num_words++;
        word = strtok(NULL, " ");
    }

    return num_words;
}

int calculate_sentiment_score(char *sentence)
{
    int sentiment_score = 0;
    char *word = strtok(sentence, " ");

    while (word)
    {
        int sentiment = get_sentiment_value(word);
        sentiment_score += sentiment;
        word = strtok(NULL, " ");
    }

    return sentiment_score;
}

int get_sentiment_value(char *word)
{
    int sentiment_value = 0;

    if (strcmp(word, "happy") == 0)
    {
        sentiment_value = 1;
    }
    else if (strcmp(word, "sad") == 0)
    {
        sentiment_value = -1;
    }
    else if (strcmp(word, "good") == 0)
    {
        sentiment_value = 1;
    }
    else if (strcmp(word, "bad") == 0)
    {
        sentiment_value = -1;
    }

    return sentiment_value;
}