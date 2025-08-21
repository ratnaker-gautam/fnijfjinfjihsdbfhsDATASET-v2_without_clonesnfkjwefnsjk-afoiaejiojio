//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define NUM_SENTIMENTS 4

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    char *sentiment;
    int positive;
    int negative;
    int neutral;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 0, 0, 0},
    {"sad", 0, 0, 0},
    {"angry", 0, 0, 0},
    {"excited", 0, 0, 0}
};

void initializeSentiments() {
    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        sentiments[i].positive = 0;
        sentiments[i].negative = 0;
        sentiments[i].neutral = 0;
    }
}

void addWordToSentiment(Sentiment *sentiment, char *word) {
    if (strcmp(word, "happy") == 0) {
        sentiment->positive++;
    } else if (strcmp(word, "sad") == 0) {
        sentiment->negative++;
    } else if (strcmp(word, "angry") == 0) {
        sentiment->negative++;
    } else if (strcmp(word, "excited") == 0) {
        sentiment->positive++;
    } else {
        sentiment->neutral++;
    }
}

void analyzeSentiment(char *sentence) {
    initializeSentiments();

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        WordCount *wordCount = NULL;
        for (int i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(sentiments[i].sentiment, token) == 0) {
                wordCount = &sentiments[i];
                break;
            }
        }

        if (wordCount!= NULL) {
            addWordToSentiment(wordCount, token);
        }

        token = strtok(NULL, " ");
    }

    for (int i = 0; i < NUM_SENTIMENTS; i++) {
        printf("Sentiment: %s\n", sentiments[i].sentiment);
        printf("Positive: %d\n", sentiments[i].positive);
        printf("Negative: %d\n", sentiments[i].negative);
        printf("Neutral: %d\n", sentiments[i].neutral);
        printf("\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    analyzeSentiment(sentence);

    return 0;
}