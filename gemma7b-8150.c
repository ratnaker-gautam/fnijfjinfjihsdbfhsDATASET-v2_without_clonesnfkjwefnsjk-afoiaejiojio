//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTIMENT_WORDS 20

typedef struct SentimentWord {
    char *word;
    int sentiment;
} SentimentWord;

SentimentWord sentimentWords[MAX_SENTIMENT_WORDS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"fearful", -1},
    {"peaceful", 1},
    {"curious", 1},
    {"optimistic", 1},
    {"pessimistic", -1},
    {"doubtful", -1},
    {"hopeful", 1},
    {"confident", 1},
    {"ashamed", -1},
    {"guilty", -1},
    {"proud", 1},
    {"thankful", 1},
    {"grateful", 1},
    {"resentful", -1},
    {"jealous", -1},
    {"envious", -1}
};

int sentimentAnalysis(char *sentence) {
    int i = 0;
    int sentimentScore = 0;
    char *word;

    // Iterate over the sentiment words
    for (i = 0; i < MAX_SENTIMENT_WORDS; i++) {
        word = sentimentWords[i].word;

        // Check if the word is in the sentence
        if (strstr(sentence, word) != NULL) {
            // Add the sentiment score of the word to the total score
            sentimentScore += sentimentWords[i].sentiment;
        }
    }

    return sentimentScore;
}

int main() {
    char *sentence = "I am happy that I am alive. I am grateful for my friends.";

    int sentimentScore = sentimentAnalysis(sentence);

    printf("The sentiment score for the sentence is: %d\n", sentimentScore);

    return 0;
}