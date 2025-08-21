//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence)
{
    int i = 0;
    int sentiment = 0;
    char word[MAX_SENTENCE_LENGTH];

    // Tokenize the sentence
    char *token = strtok(sentence, " ");

    // Iterate over the tokens
    while (token)
    {
        // Remove punctuation and convert to lowercase
        char clean_word[MAX_SENTENCE_LENGTH];
        strcpy(clean_word, token);
        clean_word[0] = tolower(clean_word[0]);
        clean_word[strcspn(clean_word, "abcdefghijklmnopqrst")] = '\0';

        // Assign sentiment score based on word meaning
        int score = sentiment_score(clean_word);
        sentiment += score;
        token = strtok(NULL, " ");
    }

    // Return the overall sentiment score
    return sentiment;
}

int sentiment_score(char *word)
{
    int score = 0;

    // Positive words
    if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0 || strcmp(word, "good") == 0)
    {
        score = 2;
    }
    // Neutral words
    else if (strcmp(word, "neutral") == 0)
    {
        score = 0;
    }
    // Negative words
    else if (strcmp(word, "sad") == 0 || strcmp(word, "angry") == 0 || strcmp(word, "bad") == 0)
    {
        score = -2;
    }

    return score;
}

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];

    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Analyze the sentiment of the sentence
    int sentiment = sentiment_analysis(sentence);

    // Print the sentiment score
    printf("The sentiment score for the sentence is: %d\n", sentiment);

    return 0;
}