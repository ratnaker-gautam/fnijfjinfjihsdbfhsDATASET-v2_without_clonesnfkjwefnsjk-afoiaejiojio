//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence)
{
    int sentiment_score = 0;
    char *words[] = {"good", "bad", "excellent", "terrible", "great", "awful"};

    // Iterate over the words in the sentence
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++)
    {
        // Check if the word is in the list of positive words
        if (strstr(sentence, words[0]) || strstr(sentence, words[1]) || strstr(sentence, words[2]))
        {
            sentiment_score++;
        }

        // Check if the word is in the list of negative words
        if (strstr(sentence, words[3]) || strstr(sentence, words[4]) || strstr(sentence, words[5]))
        {
            sentiment_score--;
        }
    }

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
    if (sentiment_score > 0)
    {
        printf("The sentence has a positive sentiment.\n");
    }
    else if (sentiment_score < 0)
    {
        printf("The sentence has a negative sentiment.\n");
    }
    else
    {
        printf("The sentence has a neutral sentiment.\n");
    }

    return 0;
}