//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isSeparator(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    char text[100000];
    fgets(text, sizeof(text), stdin);

    char *token = strtok(text, " \t\n");
    while (token != NULL) {
        toLower(token);
        int found = 0;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
        }
        token = strtok(NULL, " \t\n");
    }

    printf("\n-------- WORD FREQUENCY COUNTER --------\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    return 0;
}