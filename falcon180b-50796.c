//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

typedef struct {
    WordCount words[MAX_WORDS];
    int numWords;
} SpamDetector;

void initSpamDetector(SpamDetector *detector) {
    detector->numWords = 0;
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void addWord(SpamDetector *detector, char *word) {
    if (detector->numWords >= MAX_WORDS) {
        return;
    }
    WordCount *wc = &detector->words[detector->numWords];
    strcpy(wc->word, word);
    wc->count = 1;
    detector->numWords++;
}

int isSpam(SpamDetector *detector, char *message) {
    int totalWords = 0;
    int spamWords = 0;
    char *word = strtok(message, " ");
    while (word!= NULL) {
        totalWords++;
        WordCount *wc = NULL;
        int i;
        for (i = 0; i < detector->numWords; i++) {
            if (strcmp(wc->word, word) == 0) {
                wc->count++;
                spamWords++;
                break;
            }
        }
        if (i == detector->numWords) {
            addWord(detector, word);
        }
        word = strtok(NULL, " ");
    }
    return ((float)spamWords / totalWords) > 0.1;
}

int main() {
    SpamDetector detector;
    initSpamDetector(&detector);
    char message[1000];
    while (fgets(message, sizeof(message), stdin)!= NULL) {
        if (isSpam(&detector, message)) {
            printf("Spam detected!\n");
        } else {
            printf("No spam detected.\n");
        }
    }
    return 0;
}