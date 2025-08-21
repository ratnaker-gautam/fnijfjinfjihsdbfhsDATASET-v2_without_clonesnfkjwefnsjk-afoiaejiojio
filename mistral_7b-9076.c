//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: sophisticated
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
    int i;

    for (i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    FILE *file;
    Word wordList[MAX_WORDS];
    int numWords = 0;
    int i;
    char line[1024];
    char word[WORD_LENGTH];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        toLower(line);
        char *token = strtok(line, " \t\n");

        while (token != NULL) {
            strcpy(word, token);
            int found = 0;

            for (i = 0; i < numWords; i++) {
                if (strcmp(wordList[i].word, word) == 0) {
                    wordList[i].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                strcpy(wordList[numWords].word, word);
                wordList[numWords++].count = 1;
            }

            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    printf("\nWord frequencies:\n");

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordList[i].word, wordList[i].count);
    }

    return 0;
}