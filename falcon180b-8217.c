//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} SpamDetector;

void initSpamDetector(SpamDetector* spamDetector) {
    spamDetector->numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        spamDetector->words[i].count = 0;
    }
}

void addWord(SpamDetector* spamDetector, char* word) {
    for (int i = 0; i < spamDetector->numWords; i++) {
        if (strcmp(spamDetector->words[i].word, word) == 0) {
            spamDetector->words[i].count++;
            return;
        }
    }
    if (spamDetector->numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(spamDetector->words[spamDetector->numWords].word, word);
    spamDetector->words[spamDetector->numWords].count = 1;
    spamDetector->numWords++;
}

int isSpam(SpamDetector* spamDetector, char* email) {
    int spamScore = 0;
    char* word = strtok(email, " ");
    while (word!= NULL) {
        for (int i = 0; i < spamDetector->numWords; i++) {
            if (strcmp(spamDetector->words[i].word, word) == 0) {
                spamScore += spamDetector->words[i].count;
                break;
            }
        }
        word = strtok(NULL, " ");
    }
    return spamScore >= 5;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <email>\n", argv[0]);
        return 1;
    }
    char* email = argv[1];
    SpamDetector spamDetector;
    initSpamDetector(&spamDetector);
    addWord(&spamDetector, "viagra");
    addWord(&spamDetector, "cialis");
    addWord(&spamDetector, "win");
    addWord(&spamDetector, "earn");
    addWord(&spamDetector, "money");
    if (isSpam(&spamDetector, email)) {
        printf("Spam detected!\n");
    } else {
        printf("Not spam.\n");
    }
    return 0;
}