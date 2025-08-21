//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20
#define SPAM_THRESHOLD 0.8

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords;

void processWord(char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

int isSpam(char *text) {
    int i, numSpamWords = 0;
    for (i = 0; i < numWords; i++) {
        if (strstr(text, words[i].word)) {
            numSpamWords++;
        }
    }
    return ((float) numSpamWords / strlen(text)) >= SPAM_THRESHOLD;
}

int main() {
    char text[100000];
    char word[MAX_WORD_LENGTH];
    int i, j;

    printf("Enter text to analyze: ");
    fgets(text, sizeof(text), stdin);

    numWords = 0;
    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            j = 0;
            while (isalpha(text[i + j]) && j < MAX_WORD_LENGTH - 1) {
                word[j] = tolower(text[i + j]);
                j++;
            }
            word[j] = '\0';
            processWord(word);
        }
    }

    if (isSpam(text)) {
        printf("The text is likely spam.\n");
    } else {
        printf("The text is likely not spam.\n");
    }

    return 0;
}