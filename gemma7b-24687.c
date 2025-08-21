//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a function to calculate sentiment score
int calculateSentimentScore(char *sentence)
{
    // Count the number of positive and negative words in the sentence
    int positiveWordsCount = countPositiveWords(sentence);
    int negativeWordsCount = countNegativeWords(sentence);

    // Calculate the sentiment score
    int sentimentScore = (positiveWordsCount - negativeWordsCount) * 100;

    return sentimentScore;
}

// Define a function to count positive words in a sentence
int countPositiveWords(char *sentence)
{
    // Create an array of positive words
    char *positiveWords[] = {"happy", "joy", "good", "great", "excellent", "wonderful"};

    // Iterate over the sentence and count the number of positive words
    int positiveWordsCount = 0;
    char *word = strtok(sentence, " ");
    while (word)
    {
        for (int i = 0; i < 6; i++)
        {
            if (strcmp(word, positiveWords[i]) == 0)
            {
                positiveWordsCount++;
            }
        }
        word = strtok(NULL, " ");
    }

    return positiveWordsCount;
}

// Define a function to count negative words in a sentence
int countNegativeWords(char *sentence)
{
    // Create an array of negative words
    char *negativeWords[] = {"sad", "sorry", "bad", "terrible", "awful", "horrible"};

    // Iterate over the sentence and count the number of negative words
    int negativeWordsCount = 0;
    char *word = strtok(sentence, " ");
    while (word)
    {
        for (int i = 0; i < 6; i++)
        {
            if (strcmp(word, negativeWords[i]) == 0)
            {
                negativeWordsCount++;
            }
        }
        word = strtok(NULL, " ");
    }

    return negativeWordsCount;
}

int main()
{
    // Get the sentence from the user
    char sentence[100];
    printf("Enter a sentence: ");
    fgets(sentence, 100, stdin);

    // Calculate the sentiment score
    int sentimentScore = calculateSentimentScore(sentence);

    // Print the sentiment score
    printf("The sentiment score is: %d", sentimentScore);

    return 0;
}