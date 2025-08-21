//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100

int main()
{
    char text[MAX_WORDS];
    char word[MAX_WORDS];
    int i, word_count = 0, sentiment_score = 0, positive_words = 0, negative_words = 0;
    FILE *fp;

    fp = fopen("romeo_and_juliet.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return 1;
    }

    // Read text from the file
    fgets(text, MAX_WORDS, fp);

    // Close the file
    fclose(fp);

    // Tokenize the text
    word_count = tokenize(text, word);

    // Calculate sentiment score
    sentiment_score = calculate_sentiment(word);

    // Count positive and negative words
    positive_words = count_positive_words(word);
    negative_words = count_negative_words(word);

    // Print results
    printf("Text: %s\n", text);
    printf("Word count: %d\n", word_count);
    printf("Sentiment score: %d\n", sentiment_score);
    printf("Positive words: %d\n", positive_words);
    printf("Negative words: %d\n", negative_words);

    return 0;
}

int tokenize(char *text, char *word)
{
    int i, word_count = 0;

    // Split the text into words
    char *ptr = strtok(text, " ");
    while (ptr)
    {
        strcpy(word, ptr);
        word_count++;
        ptr = strtok(NULL, " ");
    }

    return word_count;
}

int calculate_sentiment(char *word)
{
    int sentiment_score = 0;

    // Check if the word is positive or negative
    if (is_positive_word(word))
    {
        sentiment_score++;
    }
    else if (is_negative_word(word))
    {
        sentiment_score--;
    }

    return sentiment_score;
}

int count_positive_words(char *word)
{
    int positive_words = 0;

    // Check if the word is positive
    if (is_positive_word(word))
    {
        positive_words++;
    }

    return positive_words;
}

int count_negative_words(char *word)
{
    int negative_words = 0;

    // Check if the word is negative
    if (is_negative_word(word))
    {
        negative_words++;
    }

    return negative_words;
}

int is_positive_word(char *word)
{
    char *positive_words[] = {"happy", "joy", "love", "good", "bright"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, positive_words[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

int is_negative_word(char *word)
{
    char *negative_words[] = {"sad", "hate", "anger", "fear", "sadness"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, negative_words[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}