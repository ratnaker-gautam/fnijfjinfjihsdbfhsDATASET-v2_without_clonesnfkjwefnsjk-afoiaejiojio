//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 256

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentiment = analyze_sentiment(sentence);

    switch (sentiment)
    {
        case 0:
            printf("Neutral sentiment\n");
            break;
        case 1:
            printf("Positive sentiment\n");
            break;
        case -1:
            printf("Negative sentiment\n");
            break;
    }

    return 0;
}

int analyze_sentiment(char *sentence)
{
    // Count the occurrences of positive and negative words in the sentence
    int positive_words_count = count_words(sentence, "happy,joy,glad,cheer,fortunate,blessed");
    int negative_words_count = count_words(sentence, "sad,sadness,hate,anger,frustration,despair");

    // Calculate the sentiment score
    int sentiment = (positive_words_count - negative_words_count) / 2;

    return sentiment;
}

int count_words(char *sentence, char *word_list)
{
    char *word = strtok(sentence, " ");

    while (word)
    {
        for (char *w = word_list; *w; w++)
        {
            if (strcmp(word, w) == 0)
            {
                return 1;
            }
        }

        word = strtok(NULL, " ");
    }

    return 0;
}