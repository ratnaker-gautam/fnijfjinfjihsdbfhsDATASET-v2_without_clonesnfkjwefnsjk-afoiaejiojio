//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 50
#define THRESHOLD 0.5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *) a;
    Word *wordB = (Word *) b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *token;
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    fp = fopen("spam.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open spam.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded\n");
                exit(1);
            }
            strcpy(words[numWords].word, token);
            words[numWords].count++;
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    qsort(words, numWords, sizeof(Word), compareWords);

    for (i = 0; i < numWords; i++) {
        if (words[i].count >= THRESHOLD * numWords) {
            printf("%s\n", words[i].word);
        }
    }

    return 0;
}