//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

int main()
{
    char text[MAX_WORDS] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    char words[MAX_WORDS][MAX_WORDS] = {};
    int num_words = 0;

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token)
    {
        strcpy(words[num_words], token);
        num_words++;
        token = strtok(NULL, " ");
    }

    // Analyze the sentiment of each word
    for (int i = 0; i < num_words; i++)
    {
        int sentiment = analyze_sentiment(words[i]);
        printf("%s has a sentiment of %d\n", words[i], sentiment);
    }

    return 0;
}

int analyze_sentiment(char *word)
{
    // Sentiment dictionary
    int sentiment_dict[] = {
        -2, // Very negative
        -1, // Negative
        0, // Neutral
        1, // Positive
        2 // Very positive
    };

    // Check if the word is in the sentiment dictionary
    for (int i = 0; i < 5; i++)
    {
        if (strcmp(word, sentiment_dict[i]) == 0)
        {
            return sentiment_dict[i];
        }
    }

    // Return neutral sentiment if the word is not in the dictionary
    return 0;
}