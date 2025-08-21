//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char* keyword;
    int score;
} SentimentKeyword;

SentimentKeyword keywords[NUM_SENTIMENTS] = {{"happy", 1}, {"sad", -1}, {"angry", -1}, {"excited", 1}, {"bored", -1}, {"content", 1}};

int analyzeSentiment(char* sentence) {
    int totalScore = 0;
    int numKeywordsFound = 0;

    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(token, keywords[i].keyword) == 0) {
                totalScore += keywords[i].score;
                numKeywordsFound++;
                break;
            }
        }
        if (i == NUM_SENTIMENTS) {
            totalScore += analyzeSentimentRecursive(token);
        }
        token = strtok(NULL, " ");
    }

    if (numKeywordsFound == 0) {
        totalScore = analyzeSentimentRecursive(sentence);
    }

    return totalScore;
}

int analyzeSentimentRecursive(char* sentence) {
    int totalScore = 0;
    char* token = strtok(sentence, " ");

    while (token!= NULL) {
        int i;
        for (i = 0; i < NUM_SENTIMENTS; i++) {
            if (strcmp(token, keywords[i].keyword) == 0) {
                totalScore += keywords[i].score;
                break;
            }
        }
        if (i == NUM_SENTIMENTS) {
            totalScore += analyzeSentimentRecursive(token);
        }
        token = strtok(NULL, " ");
    }

    return totalScore;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentimentScore = analyzeSentiment(sentence);

    if (sentimentScore > 0) {
        printf("The sentiment of the sentence is positive.\n");
    } else if (sentimentScore < 0) {
        printf("The sentiment of the sentence is negative.\n");
    } else {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}