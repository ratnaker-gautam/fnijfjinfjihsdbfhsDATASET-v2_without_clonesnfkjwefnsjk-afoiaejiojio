//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTIMENT_LENGTH 256

int sentiment_analysis(char *sentence)
{
    int sentiment_score = 0;
    char *words[] = {"good", "bad", "happy", "sad", "positive", "negative"};

    // Iterate over the words in the sentence
    for (int i = 0; i < MAX_SENTIMENT_LENGTH; i++)
    {
        if (sentence[i] == '\0')
            break;

        // Check if the word is in the list of sentiment words
        for (int j = 0; j < 6; j++)
        {
            if (strcmp(sentence + i, words[j]) == 0)
            {
                // Assign a sentiment score based on the word
                switch (j)
                {
                    case 0:
                        sentiment_score += 2;
                        break;
                    case 1:
                        sentiment_score -= 2;
                        break;
                    case 2:
                        sentiment_score += 1;
                        break;
                    case 3:
                        sentiment_score -= 1;
                        break;
                    case 4:
                        sentiment_score += 1;
                        break;
                    case 5:
                        sentiment_score -= 1;
                        break;
                }
            }
        }
    }

    return sentiment_score;
}

int main()
{
    char sentence[MAX_SENTIMENT_LENGTH] = "I am happy and I am sad.";

    int sentiment_score = sentiment_analysis(sentence);

    printf("The sentiment score for the sentence is: %d\n", sentiment_score);

    return 0;
}