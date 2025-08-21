//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *w1 = (Word *)a;
    Word *w2 = (Word *)b;
    return strcmp(w1->word, w2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open logfile\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *token;
    Word words[MAX_NUM_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        numWords = 0;
        token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Warning: Too many words in line\n");
                break;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " ");
        }
        qsort(words, numWords, sizeof(Word), compareWords);
        for (int i = 0; i < numWords; i++) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(fp);
    return 0;
}