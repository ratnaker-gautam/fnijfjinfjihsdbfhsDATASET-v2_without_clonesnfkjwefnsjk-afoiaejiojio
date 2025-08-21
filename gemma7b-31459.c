//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int sentiment_analysis(char *sentence)
{
    int score = 0;
    char *words = sentence;
    char word[20];

    // Split the sentence into words
    while (words)
    {
        word[0] = '\0';
        words = strsep(words, " ");

        // Analyze each word
        if (word[0] != '\0')
        {
            if (strcmp(word, "good") == 0)
                score++;
            else if (strcmp(word, "bad") == 0)
                score--;
            else if (strcmp(word, "happy") == 0)
                score++;
            else if (strcmp(word, "sad") == 0)
                score--;
            else if (strcmp(word, "excited") == 0)
                score++;
            else if (strcmp(word, "worried") == 0)
                score--;
        }
    }

    return score;
}

int main()
{
    char sentence[200];

    printf("Enter a sentence: ");
    fgets(sentence, 200, stdin);

    int score = sentiment_analysis(sentence);

    printf("Sentiment score: %d\n", score);

    return 0;
}