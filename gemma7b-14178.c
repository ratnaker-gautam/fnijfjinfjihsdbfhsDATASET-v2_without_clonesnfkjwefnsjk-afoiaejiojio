//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 512

void analyze_sentiment(char *sentence)
{
    int sentiment_score = 0;
    char *words[MAX_SENTENCE_LENGTH];
    char *word_ptr = sentence;

    // Tokenize the sentence into words
    while (word_ptr)
    {
        char *word = strtok(word_ptr, " ,.?:;!()[]{}\n");
        if (word)
        {
            words[sentiment_score++] = word;
            word_ptr = strtok(NULL, " ,.?:;!()[]{}\n");
        }
    }

    // Calculate the sentiment score
    for (int i = 0; i < sentiment_score; i++)
    {
        char *word = words[i];
        if (word)
        {
            if (strcmp(word, "good") == 0 || strcmp(word, "excellent") == 0)
            {
                sentiment_score++;
            }
            else if (strcmp(word, "bad") == 0 || strcmp(word, "terrible") == 0)
            {
                sentiment_score--;
            }
        }
    }

    // Print the sentiment score
    printf("The sentiment score for the sentence: %d\n", sentiment_score);
}

int main()
{
    char sentence[MAX_SENTENCE_LENGTH] = "I am very happy with this product. It is excellent.";

    analyze_sentiment(sentence);

    return 0;
}