//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[1000] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    char sentiment[20] = "";

    // Calculate sentiment score
    int score = calculateSentiment(str);

    // Display sentiment score
    printf("Sentiment score: %d\n", score);

    // Analyze sentiment
    analyzeSentiment(score);

    return 0;
}

int calculateSentiment(char *str)
{
    int i = 0, score = 0;
    char word[20];

    // Iterate over the string
    while (str[i] != '\0')
    {
        // Extract words
        extractWord(str, word, i);

        // Check if the word is positive or negative
        if (isPositive(word))
            score++;
        else if (isNegative(word))
            score--;
        i++;
    }

    return score;
}

void analyzeSentiment(int score)
{
    if (score >= 0)
    {
        printf("Sentiment: Positive\n");
    }
    else
    {
        printf("Sentiment: Negative\n");
    }
}

void extractWord(char *str, char *word, int i)
{
    int j = 0;

    // Iterate over the string to find the end of the word
    while (str[i] != ' ' && str[i] != '\0')
    {
        word[j] = str[i];
        i++;
        j++;
    }

    word[j] = '\0';
}

int isPositive(char *word)
{
    char *positiveWords[] = {"good", "happy", "excellent", "great", "wonderful"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, positiveWords[i]) == 0)
            return 1;
    }

    return 0;
}

int isNegative(char *word)
{
    char *negativeWords[] = {"bad", "sad", "terrible", "awful", "horrible"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, negativeWords[i]) == 0)
            return 1;
    }

    return 0;
}