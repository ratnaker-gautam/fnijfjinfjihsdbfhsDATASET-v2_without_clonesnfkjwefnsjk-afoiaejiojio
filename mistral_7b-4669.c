//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        toLowerCase(line);
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords < MAX_WORDS) {
                    strcpy(words[numWords].word, token);
                    words[numWords].count = 1;
                    numWords++;
                } else {
                    printf("Warning: Reached maximum number of words.\n");
                }
            }
            token = strtok(NULL, " \t\n");
        }
    }

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}