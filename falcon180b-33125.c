//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 10000
#define MIN_WORD_COUNT 5
#define MAX_SPAM_SCORE 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORD_COUNT];
    int wordCount;
    int spamScore;
} SpamDetector;

void initSpamDetector(SpamDetector *detector) {
    detector->wordCount = 0;
    detector->spamScore = 0;
}

void addWord(SpamDetector *detector, char *word) {
    int i, found = 0;
    for (i = 0; i < detector->wordCount; i++) {
        if (strcmp(detector->words[i].word, word) == 0) {
            detector->words[i].count++;
            found = 1;
            break;
        }
    }
    if (!found) {
        if (detector->wordCount >= MAX_WORD_COUNT) {
            printf("Error: Maximum word count reached.\n");
            exit(1);
        }
        strcpy(detector->words[detector->wordCount].word, word);
        detector->words[detector->wordCount].count = 1;
        detector->wordCount++;
    }
}

void calculateSpamScore(SpamDetector *detector) {
    int i, totalCount = 0;
    for (i = 0; i < detector->wordCount; i++) {
        totalCount += detector->words[i].count;
    }
    detector->spamScore = totalCount / detector->wordCount;
}

int isSpam(SpamDetector *detector) {
    return detector->spamScore >= MAX_SPAM_SCORE;
}

int main() {
    SpamDetector detector;
    initSpamDetector(&detector);
    char word[MAX_WORD_LENGTH];
    while (scanf("%s", word)!= EOF) {
        addWord(&detector, word);
    }
    calculateSpamScore(&detector);
    if (isSpam(&detector)) {
        printf("Spam detected.\n");
    } else {
        printf("No spam detected.\n");
    }
    return 0;
}