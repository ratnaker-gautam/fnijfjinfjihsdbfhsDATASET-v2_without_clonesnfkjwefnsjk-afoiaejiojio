//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *) a;
    Word *wordB = (Word *) b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int isSpam(char *email) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        words[numWords].word[0] = '\0';
        strcat(words[numWords].word, line);
        numWords++;
    }

    fclose(fp);

    qsort(words, numWords, sizeof(Word), compareWords);

    for (i = 0; i < numWords; i++) {
        if (strstr(email, words[i].word)!= NULL) {
            return 1;
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    char email[MAX_WORD_LENGTH];

    printf("Enter an email address: ");
    fgets(email, MAX_WORD_LENGTH, stdin);

    if (isSpam(email)) {
        printf("Email is spam.\n");
    } else {
        printf("Email is not spam.\n");
    }

    return 0;
}