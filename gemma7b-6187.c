//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SENTIMENT_ANALYSIS_MAGIC_NUMBER 42

int main()
{
    char sentiment_analysis_string[1000] = "The quick brown fox jumps over the lazy dog. The early bird gets the worm. The cat sat on the mat.";
    int sentiment_analysis_score = calculate_sentiment_analysis_score(sentiment_analysis_string);

    printf("Sentiment analysis score: %d\n", sentiment_analysis_score);

    return 0;
}

int calculate_sentiment_analysis_score(char *string)
{
    int score = 0;
    int word_count = count_words(string);
    int positive_word_count = count_positive_words(string);
    int negative_word_count = count_negative_words(string);

    score = (positive_word_count - negative_word_count) / word_count * SENTIMENT_ANALYSIS_MAGIC_NUMBER;

    return score;
}

int count_words(char *string)
{
    int word_count = 0;
    char *word = strtok(string, " ");

    while (word)
    {
        word_count++;
        word = strtok(NULL, " ");
    }

    return word_count;
}

int count_positive_words(char *string)
{
    int positive_word_count = 0;
    char *word = strtok(string, " ");

    while (word)
    {
        if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0 || strcmp(word, "good") == 0)
        {
            positive_word_count++;
        }
        word = strtok(NULL, " ");
    }

    return positive_word_count;
}

int count_negative_words(char *string)
{
    int negative_word_count = 0;
    char *word = strtok(string, " ");

    while (word)
    {
        if (strcmp(word, "sad") == 0 || strcmp(word, "anger") == 0 || strcmp(word, "hate") == 0)
        {
            negative_word_count++;
        }
        word = strtok(NULL, " ");
    }

    return negative_word_count;
}