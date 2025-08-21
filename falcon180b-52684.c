//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 64

typedef struct {
    char *word;
    int freq;
} WordFreq;

typedef struct {
    WordFreq *words;
    int numWords;
} TextSummary;

void readText(FILE *fp, char *text) {
    int len = 0;
    char ch;

    while ((ch = fgetc(fp))!= EOF) {
        if (isalnum(ch)) {
            text[len++] = tolower(ch);
        }
    }
    text[len] = '\0';
}

void tokenize(char *text, char **tokens) {
    int i = 0;
    char *token;

    token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        tokens[i++] = token;
        token = strtok(NULL, ",.?!;:");
    }
}

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void countWords(char **tokens, WordFreq *words, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        words[i].word = tokens[i];
        words[i].freq = 1;
    }

    qsort(words, numWords, sizeof(WordFreq), compareWords);
}

void printSummary(TextSummary *summary) {
    int i;

    for (i = 0; i < summary->numWords; i++) {
        printf("%s: %d\n", summary->words[i].word, summary->words[i].freq);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char text[MAX_WORD_LEN * 10000];
    char *tokens[MAX_WORDS];
    WordFreq words[MAX_WORDS];
    TextSummary summary;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readText(fp, text);
    fclose(fp);

    tokenize(text, tokens);
    countWords(tokens, words, MAX_WORDS);

    summary.words = words;
    summary.numWords = MAX_WORDS;

    printSummary(&summary);

    return 0;
}