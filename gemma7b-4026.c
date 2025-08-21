//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 256

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];

    // Get the sentence from the user
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove the newline character from the end of the sentence
    sentence[strcspn(sentence, "\n")] = '\0';

    // Calculate the sentiment of the sentence
    int sentiment = calculate_sentiment(sentence);

    // Print the sentiment of the sentence
    printf("The sentiment of the sentence is: ");
    switch (sentiment)
    {
        case 0:
            printf("Neutral\n");
            break;
        case 1:
            printf("Positive\n");
            break;
        case -1:
            printf("Negative\n");
            break;
    }

    return 0;
}

int calculate_sentiment(char *sentence)
{
    // Count the number of positive and negative words in the sentence
    int num_positive_words = count_positive_words(sentence);
    int num_negative_words = count_negative_words(sentence);

    // Calculate the sentiment score
    int sentiment = (num_positive_words - num_negative_words) / 2;

    // Return the sentiment score
    return sentiment;
}

int count_positive_words(char *sentence)
{
    // Create an array of positive words
    char *positive_words[] = {"good", "happy", "joy", "love", "peace", "strong", "smart", "beautiful", "excellent", "marvelous"};

    // Iterate over the sentence and count the number of positive words
    int num_positive_words = 0;
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (sentence[i] == positive_words[j][0] && sentence[i + 1] == positive_words[j][1] && sentence[i + 2] == positive_words[j][2])
            {
                num_positive_words++;
            }
        }
    }

    // Return the number of positive words
    return num_positive_words;
}

int count_negative_words(char *sentence)
{
    // Create an array of negative words
    char *negative_words[] = {"bad", "sad", "hate", "fear", "pain", "weak", "foolish", "dirty", "terrible", "awful"};

    // Iterate over the sentence and count the number of negative words
    int num_negative_words = 0;
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (sentence[i] == negative_words[j][0] && sentence[i + 1] == negative_words[j][1] && sentence[i + 2] == negative_words[j][2])
            {
                num_negative_words++;
            }
        }
    }

    // Return the number of negative words
    return num_negative_words;
}