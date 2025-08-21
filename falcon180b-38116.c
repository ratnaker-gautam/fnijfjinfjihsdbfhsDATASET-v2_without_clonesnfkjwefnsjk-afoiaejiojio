//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_LEN 50

typedef struct {
    char word[MAX_LEN];
    int count;
} Word;

Word words[MAX_WORDS];
int numWords = 0;

void loadWords(char *filename) {
    FILE *fp;
    char line[MAX_LEN];
    char *token;
    Word *w;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LEN, fp)!= NULL) {
        w = &words[numWords];
        strcpy(w->word, line);
        w->count = 1;
        numWords++;
    }

    fclose(fp);
}

void printWords() {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char input[MAX_LEN];
    char *token;
    int i, j, k;
    Word *w;

    printf("Enter a sentence: ");
    fgets(input, MAX_LEN, stdin);

    token = strtok(input, " ");
    while (token!= NULL) {
        w = &words[0];
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, w->word) == 0) {
                w->count++;
                break;
            }
            w++;
        }
        if (i == numWords) {
            if (numWords < MAX_WORDS) {
                strcpy(w->word, token);
                w->count = 1;
                numWords++;
            }
        }
        token = strtok(NULL, " ");
    }

    printf("Frequency of words:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }

    return 0;
}