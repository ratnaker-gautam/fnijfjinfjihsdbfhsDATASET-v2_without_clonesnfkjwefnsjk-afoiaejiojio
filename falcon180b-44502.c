//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: Sherlock Holmes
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

void readFile(FILE *file, char *text) {
    char ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            text[i++] = tolower(ch);
        } else if (isspace(ch)) {
            text[i] = '\0';
            i = 0;
        }
    }

    text[i] = '\0';
}

void countWords(char *text, WordCount words[MAX_WORDS]) {
    char *token;
    int i = 0;

    token = strtok(text, ",.!?;:");

    while (token!= NULL && i < MAX_WORDS) {
        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;

        token = strtok(NULL, ",.!?;:");
    }
}

void printWords(WordCount words[MAX_WORDS]) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char text[MAX_WORD_LENGTH * 1000];
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    readFile(file, text);
    countWords(text, words);
    printWords(words);

    fclose(file);

    return 0;
}