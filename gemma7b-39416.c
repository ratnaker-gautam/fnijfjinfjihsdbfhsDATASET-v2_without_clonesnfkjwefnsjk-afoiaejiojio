//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000

int main()
{
    char text[MAX_WORDS];
    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    int sentiment_score = sentiment_analysis(text);

    if (sentiment_score > 0)
    {
        printf("Sentiment score: Positive\n");
    }
    else if (sentiment_score < 0)
    {
        printf("Sentiment score: Negative\n");
    }
    else
    {
        printf("Sentiment score: Neutral\n");
    }

    return 0;
}

int sentiment_analysis(char *text)
{
    int words_count = 0;
    char *words[MAX_WORDS];
    char *word;

    word = strtok(text, " ");
    while (word)
    {
        words[words_count++] = word;
        word = strtok(NULL, " ");
    }

    int sentiment_score = 0;
    for (int i = 0; i < words_count; i++)
    {
        if (words[i] != NULL)
        {
            if (words[i][0] >= 'a' && words[i][0] <= 'z')
            {
                sentiment_score += sentiment_word(words[i]);
            }
        }
    }

    return sentiment_score;
}

int sentiment_word(char *word)
{
    int score = 0;

    if (strcmp(word, "happy") == 0)
    {
        score += 3;
    }
    else if (strcmp(word, "good") == 0)
    {
        score += 2;
    }
    else if (strcmp(word, "great") == 0)
    {
        score += 3;
    }
    else if (strcmp(word, "excellent") == 0)
    {
        score += 4;
    }
    else if (strcmp(word, "wonderful") == 0)
    {
        score += 4;
    }
    else if (strcmp(word, "sad") == 0)
    {
        score -= 2;
    }
    else if (strcmp(word, "bad") == 0)
    {
        score -= 2;
    }
    else if (strcmp(word, "terrible") == 0)
    {
        score -= 3;
    }
    else if (strcmp(word, "awful") == 0)
    {
        score -= 3;
    }

    return score;
}