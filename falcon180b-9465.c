//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: cheerful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<stdbool.h>

#define MAX_SENTENCE_LENGTH 1000
#define NUM_SENTIMENTS 6

typedef struct {
    char* keyword;
    int score;
} Sentiment;

Sentiment sentiments[NUM_SENTIMENTS] = {
    {"happy", 1},
    {"sad", -1},
    {"angry", -1},
    {"excited", 1},
    {"disappointed", -1},
    {"surprised", 1}
};

int countWords(char* sentence) {
    int count = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

int calculateSentimentScore(char* sentence) {
    int score = 0;
    int i;
    for (i = 0; i < NUM_SENTIMENTS; i++) {
        if (strcasestr(sentence, sentiments[i].keyword)) {
            score += sentiments[i].score;
        }
    }
    return score;
}

void printSentiment(int score) {
    if (score > 0) {
        printf("The sentiment is positive.\n");
    } else if (score < 0) {
        printf("The sentiment is negative.\n");
    } else {
        printf("The sentiment is neutral.\n");
    }
}

int main() {
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);
    int numWords = countWords(sentence);
    int sentimentScore = calculateSentimentScore(sentence);
    printf("The sentence has %d words.\n", numWords);
    printSentiment(sentimentScore);
    return 0;
}