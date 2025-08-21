//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void loadWords(Word words[], int numWords) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i = 0;

    fp = fopen("words.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        words[i].count = 0;
        strcpy(words[i].word, line);
        i++;
    }

    fclose(fp);
}

int isSpam(char *message, Word words[], int numWords) {
    int i, j, k;
    int totalWords = 0;
    int spamWords = 0;
    int messageLength = strlen(message);

    for (i = 0; i < messageLength; i++) {
        if (isalpha(message[i])) {
            totalWords++;

            for (j = 0; j < numWords; j++) {
                if (strcmp(message + i, words[j].word) == 0) {
                    words[j].count++;
                    if (words[j].count > 1) {
                        spamWords++;
                    }
                    break;
                }
            }
        }
    }

    if (totalWords > 0) {
        return (float)spamWords / totalWords > 0.1;
    } else {
        return 0;
    }
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char message[MAX_WORD_LENGTH];

    loadWords(words, numWords);

    printf("Enter a message to check for spam:\n");
    fgets(message, MAX_WORD_LENGTH, stdin);

    if (isSpam(message, words, numWords)) {
        printf("This message is spam.\n");
    } else {
        printf("This message is not spam.\n");
    }

    return 0;
}