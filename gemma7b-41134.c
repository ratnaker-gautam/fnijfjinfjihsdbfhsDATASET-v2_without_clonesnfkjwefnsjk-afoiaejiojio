//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <string.h>

int sentiment_analysis(char *sentence)
{
    int positive_words = 0;
    int negative_words = 0;
    int neutral_words = 0;

    // Create an array of positive words
    char *positive_words_arr[] = {"happy", "joy", "good", "great", "wonderful", "excellent", "fantastic", "marvelous", "fortunate", "fortunate"};

    // Create an array of negative words
    char *negative_words_arr[] = {"sad", "angry", "frustrated", "depressed", "hate", "terrible", "awful", "horrible", "awful", "gloomy"};

    // Iterate over the sentence words
    char *word = strtok(sentence, " ");
    while (word)
    {
        // Check if the word is positive
        for (int i = 0; i < sizeof(positive_words_arr) / sizeof(char *); i++)
        {
            if (strcmp(word, positive_words_arr[i]) == 0)
            {
                positive_words++;
            }
        }

        // Check if the word is negative
        for (int i = 0; i < sizeof(negative_words_arr) / sizeof(char *); i++)
        {
            if (strcmp(word, negative_words_arr[i]) == 0)
            {
                negative_words++;
            }
        }

        // Check if the word is neutral
        if (strcmp(word, "the") == 0 || strcmp(word, "a") == 0 || strcmp(word, "of") == 0)
        {
            neutral_words++;
        }

        word = strtok(NULL, " ");
    }

    // Calculate the sentiment score
    int sentiment_score = (positive_words - negative_words) * 100 / (positive_words + negative_words + neutral_words);

    return sentiment_score;
}

int main()
{
    char sentence[] = "I am happy today, but I am also sad about the weather.";

    int sentiment_score = sentiment_analysis(sentence);

    printf("The sentiment score for the sentence is: %d", sentiment_score);

    return 0;
}