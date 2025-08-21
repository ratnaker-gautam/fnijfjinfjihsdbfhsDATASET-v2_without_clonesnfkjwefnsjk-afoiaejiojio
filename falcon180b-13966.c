//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define NUM_SENTIMENTS 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int score;
} WordScore;

typedef struct {
    WordScore words[MAX_SENTENCE_LENGTH];
    int totalScore;
} SentimentScore;

char *sentimentWords[NUM_SENTIMENTS] = {"happy", "sad", "angry"};
int sentimentScores[NUM_SENTIMENTS] = {1, -1, -1};

void initializeSentimentScores(SentimentScore *score) {
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        strcpy(score->words[i].word, "");
        score->words[i].score = 0;
    }
    score->totalScore = 0;
}

void analyzeSentiment(char *sentence, SentimentScore *score) {
    char *token;
    int i = 0;

    token = strtok(sentence, " ");
    while (token!= NULL && i < MAX_SENTENCE_LENGTH) {
        int sentimentIndex;
        for (sentimentIndex = 0; sentimentIndex < NUM_SENTIMENTS; sentimentIndex++) {
            if (strcmp(token, sentimentWords[sentimentIndex]) == 0) {
                score->words[i].score = sentimentScores[sentimentIndex];
                break;
            }
        }
        if (sentimentIndex == NUM_SENTIMENTS) {
            score->words[i].score = 0;
        }
        strcpy(score->words[i].word, token);
        i++;
        token = strtok(NULL, " ");
    }
}

void printSentimentAnalysis(SentimentScore *score) {
    printf("Sentiment Analysis:\n");
    for (int i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        if (score->words[i].score!= 0) {
            printf("%s: %d\n", score->words[i].word, score->words[i].score);
        }
    }
    printf("Total Score: %d\n", score->totalScore);
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    SentimentScore score;

    initializeSentimentScores(&score);

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    analyzeSentiment(sentence, &score);

    printSentimentAnalysis(&score);

    return 0;
}