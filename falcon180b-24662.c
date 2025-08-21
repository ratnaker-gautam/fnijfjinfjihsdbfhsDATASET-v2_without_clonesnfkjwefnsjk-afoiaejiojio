//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int numWords;
} SpamDetector;

void initSpamDetector(SpamDetector* detector) {
    detector->numWords = 0;
}

void addWord(SpamDetector* detector, char* word) {
    if (detector->numWords >= MAX_WORDS) {
        printf("Error: Too many words!\n");
        return;
    }

    Word newWord;
    strcpy(newWord.word, word);
    newWord.count = 1;

    for (int i = 0; i < detector->numWords; i++) {
        if (strcmp(detector->words[i].word, word) == 0) {
            detector->words[i].count++;
            return;
        }
    }

    detector->words[detector->numWords++] = newWord;
}

int isSpam(SpamDetector* detector, char* message) {
    int spamScore = 0;

    char* token = strtok(message, " ");
    while (token!= NULL) {
        for (int i = 0; i < detector->numWords; i++) {
            if (strcmp(detector->words[i].word, token) == 0) {
                spamScore += detector->words[i].count;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    return spamScore > 0;
}

int main() {
    SpamDetector detector;
    initSpamDetector(&detector);

    addWord(&detector, "viagra");
    addWord(&detector, "cialis");
    addWord(&detector, "spam");
    addWord(&detector, "free");

    char* message1 = "Buy viagra now and get cialis for free!";
    char* message2 = "This is not spam";

    printf("%s is spam: %s\n", message1, isSpam(&detector, message1)? "yes" : "no");
    printf("%s is spam: %s\n", message2, isSpam(&detector, message2)? "yes" : "no");

    return 0;
}