//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define NUM_SENTIMENTS 6

typedef struct {
    char *sentiment;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"surprised", 1},
    {"disgusted", -1},
    {"fearful", -1}
};

int is_sentiment(char *word) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(word, sentiments[i].sentiment) == 0) {
            return 1;
        }
    }
    return 0;
}

int get_sentiment_score(char *sentence) {
    int i, j, k, score = 0;
    char word[MAX_WORD_LENGTH];
    for (i = 0, j = 0; i < strlen(sentence); i++) {
        if (isalpha(sentence[i])) {
            word[j++] = tolower(sentence[i]);
        } else if (j > 0) {
            word[j] = '\0';
            if (is_sentiment(word)) {
                score += sentiments[get_sentiment_index(word)].score;
            }
            j = 0;
        }
    }
    if (j > 0) {
        word[j] = '\0';
        if (is_sentiment(word)) {
            score += sentiments[get_sentiment_index(word)].score;
        }
    }
    return score;
}

int get_sentiment_index(char *sentiment) {
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcmp(sentiment, sentiments[i].sentiment) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    int score;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    score = get_sentiment_score(sentence);

    if (score > 0) {
        printf("The sentence expresses happiness.\n");
    } else if (score < 0) {
        printf("The sentence expresses sadness.\n");
    } else {
        printf("The sentence does not express a clear sentiment.\n");
    }

    return 0;
}