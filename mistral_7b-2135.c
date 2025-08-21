//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_LENGTH 50

typedef struct Word {
    char str[MAX_LENGTH];
    int count;
} Word;

void toLower(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        str[i] = tolower(str[i]);
        i++;
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n');
}

void incrementCount(Word *words, char *str) {
    int i = 0;
    while (words[i].count > 0 && strcmp(words[i].str, str) != 0) {
        i++;
    }

    if (words[i].count <= 0) {
        strcpy(words[i].str, str);
        words[i].count = 1;
    } else {
        words[i].count++;
    }
}

int main() {
    Word words[MAX_WORDS];
    char line[1000], word[MAX_LENGTH];
    int numWords = 0, i = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        toLower(line);
        char *token = strtok(line, " .,!?");
        while (token != NULL) {
            toLower(token);
            if (strlen(token) > 0 && strlen(token) < MAX_LENGTH) {
                incrementCount(words, token);
                numWords++;
            }
            token = strtok(NULL, " .,!?");
        }
    }

    printf("\nWord Frequency Counter:\n");
    for (i = 0; i < numWords; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].str, words[i].count);
        }
    }

    return 0;
}