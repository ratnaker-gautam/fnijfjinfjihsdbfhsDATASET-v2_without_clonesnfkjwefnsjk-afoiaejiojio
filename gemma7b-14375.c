//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: active
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

int main()
{
    char text[MAX_WORDS] = "I am happy today. The sun is shining, and the flowers are blooming. I am grateful for all the good things in my life.";
    char words[MAX_WORDS][MAX_WORDS];
    int word_count = 0;

    // Tokenize the text into words
    char *p = text;
    while (p)
    {
        char *word = strtok(p, " ");
        if (word)
        {
            strcpy(words[word_count], word);
            word_count++;
        }
        p = strtok(NULL, " ");
    }

    // Analyze the sentiment of each word
    int sentiment[MAX_WORDS] = {0};
    for (int i = 0; i < word_count; i++)
    {
        if (words[i][0] == 'H')
        {
            sentiment[i] = 2;
        }
        else if (words[i][0] == 'S')
        {
            sentiment[i] = 1;
        }
        else if (words[i][0] == 'N')
        {
            sentiment[i] = -1;
        }
    }

    // Calculate the overall sentiment of the text
    int overall_sentiment = 0;
    for (int i = 0; i < word_count; i++)
    {
        overall_sentiment += sentiment[i];
    }

    // Print the overall sentiment
    printf("The overall sentiment of the text is: %d\n", overall_sentiment);

    return 0;
}