//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: brave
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

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char input[100];

    printf("Enter a sentence or a word to count its frequency, type 'exit' to quit:\n");

    while (fgets(input, sizeof(input), stdin) != NULL && strcmp(input, "exit\n") != 0) {
        toLowerCase(input);
        char *token = strtok(input, " \t\n");

        if (token == NULL) {
            continue;
        }

        int found = 0;
        for (int i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            strncpy(words[numWords].word, token, WORD_LENGTH);
            words[numWords].count = 1;
            numWords++;
        }
    }

    printf("\nWord Frequencies:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}