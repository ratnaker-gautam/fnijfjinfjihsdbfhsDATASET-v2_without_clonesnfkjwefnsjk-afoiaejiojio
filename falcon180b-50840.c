//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define NUM_SENTIMENTS 3

typedef struct {
    char* keyword;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {{"happy", 1}, {"sad", -1}, {"angry", -1}};

int analyzeSentiment(char* sentence) {
    int totalScore = 0;
    int i;

    for (i = 0; i < NUM_SENTIMENTS; i++) {
        int keywordIndex = 0;
        while (sentence[keywordIndex]!= '\0' && strcasecmp(sentence[keywordIndex], sentiments[i].keyword)!= 0) {
            keywordIndex++;
        }

        if (sentence[keywordIndex]!= '\0') {
            totalScore += sentiments[i].score;
        }
    }

    return totalScore;
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    int sentimentScore = analyzeSentiment(sentence);

    if (sentimentScore > 0) {
        printf("The sentence expresses a positive sentiment.\n");
    } else if (sentimentScore < 0) {
        printf("The sentence expresses a negative sentiment.\n");
    } else {
        printf("The sentence is neutral.\n");
    }

    return 0;
}