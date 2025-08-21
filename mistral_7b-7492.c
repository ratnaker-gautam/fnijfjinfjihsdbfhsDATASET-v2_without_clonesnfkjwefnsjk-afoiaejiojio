//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool isDelimiter(char c) {
    return c == ' ' || c == '\n' || c == '\t';
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Word words[MAX_WORDS];
    int numWords = 0;

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        token = strtok(line, " \t\n");
        while (token) {
            int i;
            for (i = 0; i < numWords && strcmp(words[i].word, token); i++);
            if (i < numWords) {
                words[i].count++;
            } else {
                if (numWords >= MAX_WORDS) {
                    printf("Warning: reached maximum number of words (%d)\n", MAX_WORDS);
                    break;
                }
                strcpy(words[numWords].word, token);
                words[numWords++].count = 1;
            }
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}