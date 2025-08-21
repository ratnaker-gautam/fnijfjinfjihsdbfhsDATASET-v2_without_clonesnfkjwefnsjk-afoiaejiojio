//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1000] = "The quick brown fox jumps over the lazy dog.";

    // Calculate sentiment analysis
    int sentiment = sentiment_analysis(str);

    // Print sentiment analysis result
    if (sentiment == 0)
    {
        printf("Neutral\n");
    }
    else if (sentiment == 1)
    {
        printf("Positive\n");
    }
    else if (sentiment == -1)
    {
        printf("Negative\n");
    }

    return 0;
}

int sentiment_analysis(char *str)
{
    int count = 0;
    char *word = strtok(str, " ");

    while (word)
    {
        // Count positive words
        if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0 || strcmp(word, "good") == 0)
        {
            count++;
        }

        // Count negative words
        else if (strcmp(word, "sad") == 0 || strcmp(word, "angry") == 0 || strcmp(word, "bad") == 0)
        {
            count--;
        }

        word = strtok(NULL, " ");
    }

    // Calculate sentiment score
    int sentiment = (count / 2) * 100;

    return sentiment;
}