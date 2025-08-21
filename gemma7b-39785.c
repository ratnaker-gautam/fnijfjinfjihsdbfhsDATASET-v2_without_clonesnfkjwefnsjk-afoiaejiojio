//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int sentiment_analysis(char *text)
{
    int i, positive = 0, negative = 0, neutral = 0;
    char word[20];

    // Tokenize the text
    char *tokens = strtok(text, " ");

    // Iterate over the tokens
    for (i = 0; tokens[i] != NULL; i++)
    {
        // Remove punctuation and convert to lowercase
        strcpy(word, tokens[i]);
        word[strcspn(word, "abcdefghijklmnopqrstuvwxyz")] = '\0';
        word[0] = tolower(word[0]);

        // Check if the word is positive or negative
        if (strcmp(word, "good") == 0 || strcmp(word, "happy") == 0 || strcmp(word, "excellent") == 0)
        {
            positive++;
        }
        else if (strcmp(word, "bad") == 0 || strcmp(word, "sad") == 0 || strcmp(word, "awful") == 0)
        {
            negative++;
        }
        else
        {
            neutral++;
        }
    }

    // Calculate the sentiment score
    int score = (positive - negative) * 100 / (positive + negative + neutral);

    // Return the sentiment score
    return score;
}

int main()
{
    char text[] = "I am happy that I am learning C programming.";

    int score = sentiment_analysis(text);

    printf("The sentiment score is: %d", score);

    return 0;
}