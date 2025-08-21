//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 255

int sentiment_analysis(char *sentence)
{
    int i, positive_words = 0, negative_words = 0;
    char *positive_words_list[] = {"happy", "joy", "love", "good", "excellent", "fantastic"};
    char *negative_words_list[] = {"sad", "angry", "hate", "bad", "terrible", "awful"};

    // Iterate over the sentence and count the occurrences of positive and negative words
    for (i = 0; i < MAX_SENTENCE_LENGTH && sentence[i] != '\0'; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (strcmp(sentence + i, positive_words_list[j]) == 0)
            {
                positive_words++;
            }
            else if (strcmp(sentence + i, negative_words_list[j]) == 0)
            {
                negative_words++;
            }
        }
    }

    // Calculate the sentiment score
    int sentiment_score = (positive_words - negative_words) * 100;

    return sentiment_score;
}

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];

    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Analyze the sentiment of the sentence
    int sentiment_score = sentiment_analysis(sentence);

    // Print the sentiment score
    printf("The sentiment score for the sentence is: %d%%", sentiment_score);

    return 0;
}