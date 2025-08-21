//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

typedef struct {
    WordFrequency words[MAX_WORDS];
    int numWords;
} SpamDetector;

void initializeDetector(SpamDetector *detector) {
    detector->numWords = 0;
    memset(detector->words, 0, sizeof(WordFrequency) * MAX_WORDS);
}

int addWord(SpamDetector *detector, char *word) {
    int i;
    for (i = 0; i < detector->numWords; i++) {
        if (strcmp(detector->words[i].word, word) == 0) {
            detector->words[i].frequency++;
            return 1;
        }
    }
    if (detector->numWords >= MAX_WORDS) {
        return 0;
    }
    strcpy(detector->words[detector->numWords].word, word);
    detector->words[detector->numWords].frequency = 1;
    detector->numWords++;
    return 1;
}

int isSpam(SpamDetector *detector, char *message) {
    int totalWords = 0;
    int spamWords = 0;
    char *word = strtok(message, " ");
    while (word!= NULL) {
        totalWords++;
        if (addWord(detector, word)) {
            spamWords++;
        }
        word = strtok(NULL, " ");
    }
    return (float)spamWords / totalWords > 0.5;
}

int main() {
    SpamDetector detector;
    initializeDetector(&detector);
    char message[1000];
    while (1) {
        printf("Enter a message: ");
        fgets(message, sizeof(message), stdin);
        if (isSpam(&detector, message)) {
            printf("SPAM\n");
        } else {
            printf("NOT SPAM\n");
        }
    }
    return 0;
}