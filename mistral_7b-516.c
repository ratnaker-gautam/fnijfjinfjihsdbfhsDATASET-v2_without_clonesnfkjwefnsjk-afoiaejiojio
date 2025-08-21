//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER 1024
#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (isalpha(str[i]))
            str[i] = tolower(str[i]);
        i++;
    }
}

int isDelimiter(char c) {
    switch (c) {
        case ' ':
        case '\n':
        case '\t':
            return 1;
        default:
            return 0;
    }
}

int main() {
    FILE *file;
    char buffer[MAX_BUFFER];
    Word words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(buffer, MAX_BUFFER, file) != NULL) {
        toLowerCase(buffer);
        char *token = strtok(buffer, " \t\n");
        while (token != NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                return 1;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    for (int i = 0; i < numWords; i++) {
        for (int j = 0; j < numWords; j++) {
            if (i == j) continue;
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                numWords--;
                memmove(&words[j], &words[numWords], sizeof(Word));
                i--;
                break;
            }
        }
    }

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}