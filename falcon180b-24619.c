//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <math.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6
#define SENTIMENT_FILE "sentiments.txt"

typedef struct {
    char word[MAX_SENTENCE_LENGTH];
    int score;
} SentimentWord;

SentimentWord sentiments[NUM_SENTIMENTS] = {{"happy", 1}, {"sad", -1}, {"angry", -1}, {"excited", 1}, {"bored", -1}, {"afraid", -1}};

void loadSentiments() {
    FILE *fp = fopen(SENTIMENT_FILE, "r");
    if (fp == NULL) {
        printf("Error loading sentiment file.\n");
        exit(1);
    }

    char line[MAX_SENTENCE_LENGTH];
    while (fgets(line, MAX_SENTENCE_LENGTH, fp)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            int i;
            for (i = 0; i < NUM_SENTIMENTS; i++) {
                if (strcmp(word, sentiments[i].word) == 0) {
                    sentiments[i].score = atoi(strtok(NULL, " "));
                    break;
                }
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);
}

int analyzeSentence(char *sentence) {
    int totalScore = 0;
    int numWords = 0;

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(token, sentiments[i].word) == 0) {
                totalScore += sentiments[i].score;
                numWords++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    if (numWords == 0) {
        return 0;
    }

    return totalScore / numWords;
}

int main() {
    loadSentiments();

    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int score = analyzeSentence(sentence);

    if (score > 0) {
        printf("Positive sentiment.\n");
    } else if (score < 0) {
        printf("Negative sentiment.\n");
    } else {
        printf("Neutral sentiment.\n");
    }

    return 0;
}