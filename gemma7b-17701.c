//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    // Define a function to analyze sentiment
    int analyze_sentiment(char *sentence)
    {
        // Calculate the sentiment score
        int score = 0;
        for (int i = 0; sentence[i] != '\0'; i++)
        {
            // Positive words
            if (sentence[i] == 'a' || sentence[i] == 'e' || sentence[i] == 'i' || sentence[i] == 'o' || sentence[i] == 'u')
            {
                score++;
            }
            // Negative words
            else if (sentence[i] == 'n' || sentence[i] == 'p' || sentence[i] == 'r' || sentence[i] == 's' || sentence[i] == 't')
            {
                score--;
            }
            // Neutral words
            else
            {
                score = 0;
            }
        }

        // Return the sentiment score
        return score;
    }

    // Get the sentence to analyze
    char sentence[100];
    printf("Enter a sentence: ");
    gets(sentence);

    // Analyze the sentiment of the sentence
    int sentiment = analyze_sentiment(sentence);

    // Display the sentiment score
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