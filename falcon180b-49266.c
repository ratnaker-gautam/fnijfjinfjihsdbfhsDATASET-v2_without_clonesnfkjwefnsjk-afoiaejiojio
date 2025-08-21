//Falcon-180B DATASET v1.0 Category: Data mining ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    return strcmp(((Word*)a)->word, ((Word*)b)->word);
}

void processLine(char *line, Word *words, int *numWords) {
    char *token;
    int count = 0;

    token = strtok(line, " \t\n\r\f\v,.?!;:\"'");

    while (token!= NULL && count < MAX_WORDS) {
        if (strlen(token) > 0) {
            strcpy(words[count].word, token);
            words[count].count = 1;
            count++;
        }

        token = strtok(NULL, " \t\n\r\f\v,.?!;:\"'");
    }

    if (count > 0) {
        *numWords = count;
    }
}

void printWords(Word *words, int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    Word words[MAX_WORDS];
    int numWords = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    while (fgets(line, 1024, fp)!= NULL) {
        processLine(line, words, &numWords);
    }

    fclose(fp);

    printWords(words, numWords);

    return 0;
}