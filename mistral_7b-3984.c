//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Word {
    char *word;
    int count;
} Word;

void toLower(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        str[i] = tolower(str[i]);
    }
}

int isAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int isDelimiter(char c) {
    return c == ' ' || c == '\n' || c == '\t';
}

int main() {
    int numWords = 0;
    int capacity = 10;
    Word *words = calloc(capacity, sizeof(Word));

    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *token = strtok(line, " \t\n");
        if (token == NULL) continue;

        toLower(token);

        int index = 0;
        for (; index < numWords; index++) {
            if (strcmp(words[index].word, token) == 0) {
                words[index].count++;
                break;
            }
        }

        if (index == numWords) {
            if (numWords == capacity) {
                capacity *= 2;
                words = realloc(words, capacity * sizeof(Word));
            }
            words[numWords].word = strdup(token);
            words[numWords].count = 1;
            numWords++;
        }
    }

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }

    free(words);

    return 0;
}