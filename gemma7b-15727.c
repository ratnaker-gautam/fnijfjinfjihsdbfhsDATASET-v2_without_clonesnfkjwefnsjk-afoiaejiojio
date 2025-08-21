//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: ultraprecise
#include <stdio.h>
#include <string.h>

#define MAX_SENTIMENT_WORDS 20

typedef struct SentimentWord
{
    char word[20];
    int sentiment;
} SentimentWord;

SentimentWord sentiment_words[MAX_SENTIMENT_WORDS] =
{
    {"happy", 1},
    {"sad", -1},
    {"angry", -2},
    {"excited", 2},
    {"fearful", -3},
    {"optimistic", 3},
    {"doubtful", -4},
    {"curious", 0},
    {"joyful", 1},
    {"tormented", -2},
    {"peaceful", 0},
    {"nostalgic", 0},
    {"proud", 2},
    {"ashamed", -1},
    {"inspired", 3},
    {"discouraged", -3},
    {"motivated", 2},
    {"desperate", -2},
    {"curious", 0},
    {"reflective", 0}
};

int main()
{
    char sentence[256];

    printf("Enter a sentence: ");
    fgets(sentence, 256, stdin);

    int sentiment_score = 0;

    // Iterate over the words in the sentence
    char *word = strtok(sentence, " ");
    while (word)
    {
        // Check if the word is in the sentiment word list
        for (int i = 0; i < MAX_SENTIMENT_WORDS; i++)
        {
            if (strcmp(word, sentiment_words[i].word) == 0)
            {
                sentiment_score += sentiment_words[i].sentiment;
            }
        }
        word = strtok(NULL, " ");
    }

    // Print the sentiment score
    printf("The sentiment score for the sentence is: %d\n", sentiment_score);

    return 0;
}