//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define NUM_SENTIMENTS 3

typedef struct {
    char* word;
    int sentiment_score;
} WordSentiment;

WordSentiment words_sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1}
};

int get_sentiment_score(char* sentence) {
    int score = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(word, words_sentiments[i].word) == 0) {
                score += words_sentiments[i].sentiment_score;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
    return score;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    int length = strlen(sentence);
    if (length > 0 && sentence[length - 1] == '\n') {
        sentence[--length] = '\0';
    }
    int sentiment_score = get_sentiment_score(sentence);
    if (sentiment_score > 0) {
        printf("The sentence expresses happiness.\n");
    } else if (sentiment_score < 0) {
        printf("The sentence expresses sadness or anger.\n");
    } else {
        printf("The sentence does not express a clear sentiment.\n");
    }
    return 0;
}