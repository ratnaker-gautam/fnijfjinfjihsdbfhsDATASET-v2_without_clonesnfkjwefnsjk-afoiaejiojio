//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <string.h>

int main()
{
    char sentence[100] = "This sentence is happy and full of joy!";

    // Calculate sentiment analysis
    int sentiment = calculateSentiment(sentence);

    // Print sentiment analysis result
    if (sentiment > 0)
    {
        printf("The sentence is positive.\n");
    }
    else if (sentiment < 0)
    {
        printf("The sentence is negative.\n");
    }
    else
    {
        printf("The sentence is neutral.\n");
    }

    return 0;
}

int calculateSentiment(char *sentence)
{
    int sentiment = 0;

    // Iterate over the sentence and count the number of positive and negative words
    for (int i = 0; sentence[i] != '\0'; i++)
    {
        char word[20];

        // Extract the word from the sentence
        int j = 0;
        for (int k = i; sentence[k] != ' ' && sentence[k] != '\0'; k++)
        {
            word[j] = sentence[k];
            j++;
        }
        word[j] = '\0';

        // Check if the word is positive or negative
        if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0)
        {
            sentiment++;
        }
        else if (strcmp(word, "sad") == 0 || strcmp(word, "anger") == 0)
        {
            sentiment--;
        }
    }

    return sentiment;
}