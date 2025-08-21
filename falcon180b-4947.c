//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readResume(FILE *fp, char *buffer) {
    int ch;
    int index = 0;

    while ((ch = fgetc(fp))!= EOF) {
        if (isspace(ch)) {
            buffer[index] = '\0';
            index = 0;
        } else {
            buffer[index++] = tolower(ch);
        }
    }

    buffer[index] = '\0';
}

void tokenize(char *buffer, WordCount words[]) {
    char *token;
    int i = 0;

    token = strtok(buffer, ",.!?");

    while (token!= NULL) {
        if (i >= MAX_WORDS) {
            break;
        }

        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;

        token = strtok(NULL, ",.!?");
    }
}

void printTopWords(WordCount words[], int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char buffer[4096];
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readResume(fp, buffer);
    fclose(fp);

    tokenize(buffer, words);
    printTopWords(words, MAX_WORDS);

    return 0;
}