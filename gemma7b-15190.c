//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SENTIMENT_WORDS 1000

int main()
{
    char sentiment_words[MAX_SENTIMENT_WORDS][20];
    int sentiment_word_count = 0;

    // Load sentiment words
    FILE *fp = fopen("sentiment_words.txt", "r");
    if (fp)
    {
        char line[200];
        while (fgets(line, 200, fp) != NULL)
        {
            strcpy(sentiment_words[sentiment_word_count], line);
            sentiment_word_count++;
        }
        fclose(fp);
    }

    // Calculate sentiment score
    char text[1000];
    printf("Enter text: ");
    fgets(text, 1000, stdin);

    int sentiment_score = 0;
    for (int i = 0; i < sentiment_word_count; i++)
    {
        if (strstr(text, sentiment_words[i]) != NULL)
        {
            int word_sentiment = get_sentiment(sentiment_words[i]);
            sentiment_score += word_sentiment;
        }
    }

    // Print sentiment score
    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}

int get_sentiment(char *word)
{
    // Sentiment word dictionary
    int sentiment_values[] = {3, 2, 1, -1, -2, -3};
    char *sentiment_words[] = {"happy", "sad", "angry", "fearful", "excited", "neutral"};

    for (int i = 0; i < 6; i++)
    {
        if (strcmp(word, sentiment_words[i]) == 0)
        {
            return sentiment_values[i];
        }
    }

    return 0;
}