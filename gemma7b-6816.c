//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 1000

void sentiment_analysis(char *text)
{
    int i, positive_words = 0, negative_words = 0, neutral_words = 0;
    char *positive_words_array[] = {"happy", "joy", "good", "excellent", "wonderful", "fantastic"};
    char *negative_words_array[] = {"sad", "sadness", "hate", "anger", "terrible", "awful"};
    char *neutral_words_array[] = {"okay", "fine", "neutral", "indifferent", "neutral"};

    for (i = 0; text[i] != '\0'; i++)
    {
        // Convert text to lowercase and remove punctuation
        text[i] = tolower(text[i]) - 32;

        // Iterate over positive words
        for (int j = 0; positive_words_array[j] != NULL; j++)
        {
            if (strcmp(text + i, positive_words_array[j]) == 0)
            {
                positive_words++;
                i += strlen(positive_words_array[j]) - 1;
            }
        }

        // Iterate over negative words
        for (int j = 0; negative_words_array[j] != NULL; j++)
        {
            if (strcmp(text + i, negative_words_array[j]) == 0)
            {
                negative_words++;
                i += strlen(negative_words_array[j]) - 1;
            }
        }

        // Iterate over neutral words
        for (int j = 0; neutral_words_array[j] != NULL; j++)
        {
            if (strcmp(text + i, neutral_words_array[j]) == 0)
            {
                neutral_words++;
                i += strlen(neutral_words_array[j]) - 1;
            }
        }
    }

    // Calculate sentiment score
    int sentiment_score = (positive_words - negative_words) * 100 / (positive_words + negative_words + neutral_words);

    // Print sentiment score
    printf("Sentiment score: %d\n", sentiment_score);
}

int main()
{
    char text[] = "I am happy and excited about this new project. However, I am also concerned about the challenges that may arise.";

    sentiment_analysis(text);

    return 0;
}