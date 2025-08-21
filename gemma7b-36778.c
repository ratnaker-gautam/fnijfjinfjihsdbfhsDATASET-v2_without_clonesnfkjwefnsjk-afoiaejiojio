//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000

int main()
{
    char text[MAX_WORDS];
    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    // Remove punctuation and convert to lowercase
    char *word = strtok(text, ".?!,:");
    char lower_text[MAX_WORDS];
    strcpy(lower_text, text);
    lower_text[0] = tolower(lower_text[0]);

    // Count the number of words
    int num_words = 0;
    while (word)
    {
        num_words++;
        word = strtok(NULL, ".?!,:");
    }

    // Calculate the sentiment score
    int sentiment_score = 0;
    word = strtok(lower_text, " ");
    while (word)
    {
        char sentiment_word[20];
        strcpy(sentiment_word, word);
        sentiment_word[0] = tolower(sentiment_word[0]);

        // Positive words
        if (strcmp(sentiment_word, "happy") == 0 || strcmp(sentiment_word, "joy") == 0 || strcmp(sentiment_word, "good") == 0)
        {
            sentiment_score++;
        }

        // Negative words
        else if (strcmp(sentiment_word, "sad") == 0 || strcmp(sentiment_word, "angry") == 0 || strcmp(sentiment_word, "bad") == 0)
        {
            sentiment_score--;
        }

        word = strtok(NULL, " ");
    }

    // Print the sentiment score
    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}